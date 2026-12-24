#pragma once

#include <cassert>
#include <cstdint>
#include <optional>
#include <ranges>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

#include "engine/logging.h"
#include "entity.h"

namespace engine {

// We can explore better containers later. I'm going to assume that implementing
// sparse sets or other ECS staples is outside the scope of this, same with
// non-default allocators. We have a comically large set of components taking
// space per entity now though. We still have RAM.
template <typename T> using component_container = std::vector<std::optional<T>>;

// Whether the entity exists. The handles of destroyed entities have an older
// generation than their slot.
inline bool is_alive(const std::vector<uint32_t> &generations, entity e) {
  if (e == null_entity) {
    return false;
  }

  return e.index < generations.size() && generations[e.index] == e.generation;
}

template <typename ComponentList> class component_view;

template <typename ComponentList> class world;
template <typename... Components> class world<std::tuple<Components...>> {
private:
  template <typename ComponentList> friend class component_view;

  std::tuple<component_container<Components>...> containers_;
  std::vector<uint32_t> generations_;
  std::vector<uint32_t> free_indices_;
  std::vector<uint32_t> reserved_indices_; // Reserved from the free ones.
  uint32_t reserved_count_ = 0;            // Reserved entities that haven't been assigned storage.

  template <typename T> component_container<T> &get_container() {
    return std::get<component_container<T>>(containers_);
  }

public:
  // Picks the handle of a future entity. Doesn't touch component storage, so
  // it's safe while iterating over a view.
  entity reserve_entity() {
    if (!free_indices_.empty()) {
      const auto idx = free_indices_.back();
      free_indices_.pop_back();

      reserved_indices_.push_back(idx);

      // The generation it gets once it's created.
      return entity{.index = idx, .generation = generations_[idx] + 1};
    }

    const auto idx = static_cast<uint32_t>(generations_.size()) + reserved_count_;
    ++reserved_count_;
    return entity{.index = idx, .generation = 0};
  }

  void create_reserved_entities() {
    for (const auto idx : reserved_indices_) {
      ++generations_[idx];
    }
    reserved_indices_.clear();

    for (; reserved_count_ > 0; --reserved_count_) {
      generations_.push_back(0);

      // Don't just resize here, we want the guaranteed geometric vector growth.
      (get_container<Components>().emplace_back(std::nullopt), ...);
    }
  }

  void destroy_entity(entity e) {
    if (!is_alive(e)) {
      return;
    }

    (get_container<Components>()[e.index].reset(), ...);

    // No handle has this generation, so nothing is alive at this index until
    // it's reused, which increments it again.
    ++generations_[e.index];
    free_indices_.push_back(e.index);
  }

  bool is_alive(entity e) const { return ::engine::is_alive(generations_, e); }

  template <typename T, typename... Args> void add_component(entity e, Args &&...args) {
    if (!is_alive(e)) {
      log_error("Cannot add component to invalid/destroyed entity");
      return;
    }

    get_container<T>()[e.index].emplace(std::forward<Args>(args)...);
  }

  template <typename T> void remove_component(entity e) {
    if (!is_alive(e)) {
      return;
    }

    get_container<T>()[e.index].reset();
  }
};

// Read/write view over the listed components of a world, for systems. Exposes
// observation and component mutation, but no structural changes
// (create/destroy/add/remove). Converts to a view over fewer components.
template <typename... Components> class component_view<std::tuple<Components...>> {
public:
  template <typename... WorldComponents>
  explicit component_view(world<std::tuple<WorldComponents...>> &world)
      : containers_(&world.template get_container<Components>()...), generations_(&world.generations_) {}

  template <typename... OtherComponents>
  component_view(const component_view<std::tuple<OtherComponents...>> &other)
      : containers_(&other.template get_container<Components>()...), generations_(other.generations_) {}

  template <typename T> bool has(entity e) const {
    return is_alive(*generations_, e) && get_container<T>()[e.index].has_value();
  }

  // For components that are known to be there. Use try_get() otherwise.
  // This will misbehave badly if used incorrectly but the ergonomics are worth
  // it.
  template <typename T> T &get(entity e) const {
    assert(has<T>(e) && "Component missing on entity");
    return *get_container<T>()[e.index];
  }

  // Returns null if the entity doesn't have the component. Which is much better
  // than what will happen above.
  template <typename T> T *try_get(entity e) const { return has<T>(e) ? &get<T>(e) : nullptr; }

  // Everything the entity is made of, to spawn another one like it.
  std::vector<std::variant<Components...>> copy_components(entity e) const {
    static_assert((std::is_copy_constructible_v<Components> && ...),
                  "copy_components() needs all the components to be copyable");

    std::vector<std::variant<Components...>> copies;
    const auto copy = [&]<typename T>(std::type_identity<T>) {
      if (const auto *component = try_get<T>(e)) {
        copies.emplace_back(*component);
      }
    };
    (copy(std::type_identity<Components>{}), ...);
    return copies;
  }

  // Returns a view over the entities that have all the specified components, as
  // well as the components themselves.
  template <typename... Ts> auto query() const {
    const auto entity_count = static_cast<uint32_t>(generations_->size());

    return std::views::iota(uint32_t{0}, entity_count) | std::views::filter([view = *this](uint32_t index) {
             return (view.template get_container<Ts>()[index].has_value() && ...);
           }) |
           std::views::transform([view = *this](uint32_t index) {
             return std::tuple<entity, Ts &...>{entity{.index = index, .generation = (*view.generations_)[index]},
                                                *view.template get_container<Ts>()[index]...};
           });
  }

private:
  template <typename ComponentList> friend class component_view;

  template <typename T> component_container<T> &get_container() const {
    return *std::get<component_container<T> *>(containers_);
  }

  std::tuple<component_container<Components> *...> containers_;
  const std::vector<uint32_t> *generations_;
};
} // namespace engine
