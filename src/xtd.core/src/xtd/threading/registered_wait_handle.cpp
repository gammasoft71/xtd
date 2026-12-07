#include "../../../include/xtd/threading/registered_wait_handle.hpp"

// The `auto registered_wait_handle::unregister() -> bool;` and `auto registered_wait_handle::unregister(wait_handle& wait_object) -> bool` definitions are in `thread_pool.cpp` file.
// Because the `xtd::threading::thread_pool::async_worker_item` class needed for unregistetration is only defined in `thread_pool.cpp` file.
