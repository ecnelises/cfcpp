module;
#include <meta>
export module ledger_hidden;
import ledger;
export constexpr auto scope_only = ledger_scope;
export namespace ledger_data {
  int read() { return add(value); }
}
