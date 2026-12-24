#pragma once

#include <tuple>

namespace engine {

// Holds one of each listed resource.
template <typename ResourceList> class resource_container {
public:
  template <typename T> decltype(auto) get(this auto &self) { return std::get<T>(self.resources_); }

private:
  ResourceList resources_;
};

// Read-only view over a subset of the listed resources of a container.
template <typename ResourceList> class resource_container_view;
template <typename... Resources> class resource_container_view<std::tuple<Resources...>> {
public:
  template <typename ContainerList>
  resource_container_view(const resource_container<ContainerList> &container)
      : resources_(&container.template get<Resources>()...) {}

  template <typename T> const T &get() const { return *std::get<const T *>(resources_); }

private:
  std::tuple<const Resources *...> resources_;
};
} // namespace engine
