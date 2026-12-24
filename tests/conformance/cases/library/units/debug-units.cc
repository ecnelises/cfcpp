#include <debugging>
int calls;
namespace std {
bool is_debugger_present() noexcept { return ++calls == 2; }
} // namespace std
