#include <cwchar>
#include <type_traits>
#include <wchar.h>

static_assert(sizeof(std::mbstate_t) == 8 && alignof(std::mbstate_t) == 4);
static_assert(std::is_same_v<std::mbstate_t, mbstate_t>);

std::mbstate_t pass_state(std::mbstate_t state);
int check_state(const std::mbstate_t &state);

#ifdef PROVIDER
std::mbstate_t pass_state(std::mbstate_t state) {
  state._Wchar += 7;
  state._Byte ^= 0x5a5a;
  ++state._State;
  return state;
}
int check_state(const std::mbstate_t &state) {
  return state._Wchar == 42 && state._Byte == 0x5a58 && state._State == 0x1235
             ? 42
             : 2;
}
#else
int main() {
  mbstate_t original{35, 2, 0x1234};
  auto value = pass_state(original);
  if (original._Wchar != 35 || original._Byte != 2 || original._State != 0x1234)
    return 1;
  return check_state(value);
}
#endif
