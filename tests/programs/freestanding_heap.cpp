#include <new>

#if __STDC_HOSTED__
#error expected a freestanding build
#endif

// Exercise cfcpp's native arena size and coalescing policy.
constexpr std::size_t capacity = 65536;
void *reserve;
int retries;
void recover() {
  std::set_new_handler(nullptr);
  ::operator delete(reserve);
  ++retries;
}
int main() {
  auto first = ::operator new(0);
  auto second = ::operator new(0);
  if (!first || !second || first == second)
    return 1;
  ::operator delete(first);
  ::operator delete(second);
  auto a = ::operator new(1);
  auto b = ::operator new(63, std::align_val_t(256));
  auto c = new int[20]{};
  c[19] = 42;
  if (!b || reinterpret_cast<std::size_t>(b) % 256)
    return 2;
  ::operator delete(b, std::align_val_t(256));
  ::operator delete(a);
  int answer = c[19];
  delete[] c;
  reserve = ::operator new(capacity);
  if (::operator new(1, std::nothrow))
    return 3;
  try {
    ::operator new(1);
    return 4;
  } catch (const std::bad_alloc &) {
  }
  std::set_new_handler(recover);
  auto recovered = ::operator new(capacity, std::nothrow);
  if (!recovered || retries != 1)
    return 5;
  ::operator delete(recovered);
  if (::operator new(capacity + 1, std::nothrow))
    return 6;
  return answer;
}
