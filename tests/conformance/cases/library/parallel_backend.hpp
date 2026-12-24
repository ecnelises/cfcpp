#pragma once
#include <exception>
#include <execution>
#include <memory>
#include <span>
#include <stop_token>

namespace psr = std::execution::parallel_scheduler_replacement;
using Base = psr::parallel_scheduler_backend;
using Proxy = psr::receiver_proxy;
using Item = psr::bulk_item_receiver_proxy;
using Bytes = std::span<std::byte>;
struct Backend : Base {
  static inline int calls = 0, mode = 0, n = 0, kind = 0;
  static inline bool query = false;
  void schedule(Proxy &r, Bytes) noexcept override {
    ++calls;
    auto t = r.try_query<std::inplace_stop_token>(std::get_stop_token);
    auto u = r.try_query<std::inplace_stop_token>(std::get_stop_token);
    query = t && u && *t == *u && !r.try_query<int>(std::get_stop_token) &&
            !r.try_query<int>(std::execution::get_scheduler);
    if (mode == 1)
      r.set_error(std::make_exception_ptr(42));
    else if (mode == 2 || (t && t->stop_requested()))
      r.set_stopped();
    else
      r.set_value();
  }
  void schedule_bulk_chunked(std::size_t m, Item &r, Bytes) noexcept override {
    n = m;
    kind = 1;
    if (mode == 3) {
      r.set_stopped();
      return;
    }
    if (m > 1)
      r.execute(1, m);
    if (m)
      r.execute(0, 1);
    r.set_value();
  }
  void schedule_bulk_unchunked(std::size_t m, Item &r,
                               Bytes) noexcept override {
    n = m;
    kind = 2;
    if (mode == 4) {
      r.set_error(std::make_exception_ptr(42));
      return;
    }
    while (m) {
      --m;
      r.execute(m, m + 1);
    }
    r.set_value();
  }
};
std::shared_ptr<Base> psr::query_parallel_scheduler_backend() {
  return std::make_shared<Backend>();
}
