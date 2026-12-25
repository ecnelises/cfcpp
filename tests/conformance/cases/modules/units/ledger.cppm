module;
#include <meta>
export module ledger;
namespace ledger_data {
  export int value = 40;
  static int internal;
  export int add(int n) { return n + 2; }
  int helper(int n) { return n; }
  export using Count = int;
  using Local = long;
  export struct Entry { int n; };
  struct Detail { int n; };
}
export constexpr auto ledger_scope = ^^ledger_data;
export constexpr auto count_alias = ^^ledger_data::Count;
static_assert(std::meta::members_of(ledger_scope,
    std::meta::access_context::current()).size() == 8);
