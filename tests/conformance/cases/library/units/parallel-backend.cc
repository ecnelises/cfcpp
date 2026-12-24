#include <execution>
#include <memory>
#include <span>
namespace psr = std::execution::parallel_scheduler_replacement;
struct Custom : psr::parallel_scheduler_backend {
  using Bytes = std::span<std::byte>;
  void schedule(psr::receiver_proxy &p, Bytes) noexcept override {
    p.set_stopped();
  }
  void schedule_bulk_chunked(std::size_t, psr::bulk_item_receiver_proxy &p,
                             Bytes) noexcept override {
    p.set_stopped();
  }
  void schedule_bulk_unchunked(std::size_t, psr::bulk_item_receiver_proxy &p,
                               Bytes) noexcept override {
    p.set_stopped();
  }
};
std::shared_ptr<psr::parallel_scheduler_backend>
psr::query_parallel_scheduler_backend() {
  return std::make_shared<Custom>();
}
