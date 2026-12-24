#pragma once
#include <concepts>
#include <execution>
namespace ex = std::execution;
using namespace ex;
struct Success {};
struct Failed {};
struct Stopped {};
template <class... Sig> struct Sender {
  using sender_concept = sender_tag;
  template <class Self, class... E>
  static consteval auto get_completion_signatures() {
    return completion_signatures<Sig...>{};
  }
};
template <class... Sig> struct Sch {
  using scheduler_concept = scheduler_tag;
  int id;
  constexpr Sender<Sig...> schedule() const noexcept { return {}; }
  constexpr auto query(get_forward_progress_guarantee_t) const noexcept {
    return forward_progress_guarantee::parallel;
  }
  constexpr Sch query(get_completion_scheduler_t<set_value_t>) const noexcept {
    return *this;
  }
  constexpr Sch query(get_completion_scheduler_t<set_error_t>) const noexcept {
    return {41};
  }
  constexpr Sch
  query(get_completion_scheduler_t<set_stopped_t>) const noexcept {
    return {42};
  }
  constexpr Success query(get_completion_domain_t<set_value_t>) const noexcept {
    return {};
  }
  constexpr Failed query(get_completion_domain_t<set_error_t>) const noexcept {
    return {};
  }
  constexpr Stopped
  query(get_completion_domain_t<set_stopped_t>) const noexcept {
    return {};
  }
  constexpr bool operator==(const Sch &o) const noexcept { return id == o.id; }
};
using V = set_value_t();
using X = set_error_t(int);
using Z = set_stopped_t();
template <class Tag, class S>
concept Scheduled = requires(const S &s) {
  get_completion_scheduler<Tag>(get_env(s), env<>{});
};
template <class Tag, class S>
concept Domain =
    requires(const S &s) { get_completion_domain<Tag>(get_env(s), env<>{}); };
