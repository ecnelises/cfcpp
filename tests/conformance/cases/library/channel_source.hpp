#pragma once
#include <concepts>
#include <execution>
namespace ex = std::execution;
using namespace ex;
struct A {};
struct B {};
struct C {};
struct Sch {
  using scheduler_concept = scheduler_tag;
  int id;
  constexpr auto schedule() const noexcept { return just(); }
  constexpr auto query(get_forward_progress_guarantee_t) const noexcept {
    return forward_progress_guarantee::parallel;
  }
  constexpr bool operator==(const Sch &o) const noexcept { return id == o.id; }
};
template <class Sig> struct Tag;
template <class T, class... A> struct Tag<T(A...)> {
  using type = T;
};
template <class T, class... Sig>
concept Emits = (std::same_as<T, typename Tag<Sig>::type> || ...);
struct Info : std::forwarding_query_t {};
struct Local {};
template <class... Sig> struct Attr {
  constexpr int query(Info) const noexcept { return 42; }
  constexpr int query(Local) const noexcept { return 41; }
  constexpr Sch query(get_completion_scheduler_t<set_value_t>) const noexcept
    requires Emits<set_value_t, Sig...>
  {
    return {40};
  }
  constexpr Sch query(get_completion_scheduler_t<set_error_t>) const noexcept
    requires Emits<set_error_t, Sig...>
  {
    return {41};
  }
  constexpr Sch query(get_completion_scheduler_t<set_stopped_t>) const noexcept
    requires Emits<set_stopped_t, Sig...>
  {
    return {42};
  }
  constexpr A query(get_completion_domain_t<set_value_t>) const noexcept
    requires Emits<set_value_t, Sig...>
  {
    return {};
  }
  constexpr B query(get_completion_domain_t<set_error_t>) const noexcept
    requires Emits<set_error_t, Sig...>
  {
    return {};
  }
  constexpr C query(get_completion_domain_t<set_stopped_t>) const noexcept
    requires Emits<set_stopped_t, Sig...>
  {
    return {};
  }
};
template <class... Sig> struct Source {
  using sender_concept = sender_tag;
  constexpr Attr<Sig...> get_env() const noexcept { return {}; }
  template <class Self, class... E>
  static consteval auto get_completion_signatures() {
    return completion_signatures<Sig...>{};
  }
};
using V = set_value_t(int);
using X = set_error_t(int);
using Z = set_stopped_t();
template <class Tag, class S>
concept Scheduled = requires(const S &s) {
  get_completion_scheduler<Tag>(get_env(s), env<>{});
};
template <class Tag, class S>
concept Domain =
    requires(const S &s) { get_completion_domain<Tag>(get_env(s), env<>{}); };
struct Throwing {
  Throwing(Throwing &&) noexcept(false) {}
};
