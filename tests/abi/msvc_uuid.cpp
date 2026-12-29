// Exercise the same COMDAT from objects produced by two compilers.
struct _GUID {
  unsigned long Data1;
  unsigned short Data2, Data3;
  unsigned char Data4[8];
};
using GUID = _GUID;

struct __declspec(uuid("76543210-BA98-fedc-1234-56789ABCdef0")) Interface;
struct Interface {
  int value;
};

const GUID &identity(Interface **);
#ifdef PROVIDER
const GUID &identity(Interface **address) { return __uuidof(**address); }
#else
struct __declspec(uuid("{76543210-ba98-fedc-1234-56789abcdef0}")) Alias;
template <class... T> struct Wrapper {};
int calls;
Interface *probe() {
  ++calls;
  return nullptr;
}

int main() {
  static_assert(sizeof(GUID) == 16);
  static_assert(noexcept(__uuidof(*probe())));
  static_assert(__uuidof(Interface).Data1 == 0x76543210);
  static_assert(__uuidof(const Interface &).Data2 == 0xba98);
  static_assert(__uuidof(Interface *).Data3 == 0xfedc);
  static_assert(__uuidof(Interface[3]).Data4[7] == 0xf0);
  static_assert(__uuidof(Wrapper<Interface, int>).Data4[1] == 0x34);
  static_assert(__uuidof(0).Data1 == 0 && __uuidof(nullptr).Data4[7] == 0);
  auto &id = identity(nullptr);
  if (id.Data1 != 0x76543210 || id.Data2 != 0xba98 || id.Data3 != 0xfedc)
    return 1;
  if (&id != &__uuidof(*probe()) || &id != &__uuidof(Alias) || calls)
    return 2;
  const unsigned char tail[] = {0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf0};
  for (int i = 0; i < 8; ++i)
    if (id.Data4[i] != tail[i])
      return 3;
  return 42;
}
#endif
