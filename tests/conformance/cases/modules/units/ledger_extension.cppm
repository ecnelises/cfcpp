module;
#include <meta>
export module ledger_extension;
export import ledger;
export namespace ledger_data {
  int twice(Count n) { return n + n; }
  using Extra = unsigned;
}
static_assert(ledger_scope == ^^ledger_data);
static_assert(count_alias == ^^ledger_data::Count);
static_assert(std::meta::members_of(ledger_scope,
    std::meta::access_context::current()).size() == 6);
