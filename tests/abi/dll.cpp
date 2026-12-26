// Build each side with either cl or cfcpp. The C interface is shared
// between the two x64 targets, the C++ interface uses MSVC names.
#ifdef PROVIDER
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif

extern "C" {
extern API int values[3];
API int __stdcall bump(int);
API int *address();
API int apply(int(__cdecl *)(int), int);
}

#ifdef CPP_API
namespace exchange {
struct Box {
  int n;
  API int add(int) const;
  static API int shared;
};
API int scale(int);
API double scale(double);
} // namespace exchange
#endif

#ifdef PROVIDER
int seed() { return 7; }
extern "C" {
int values[3] = {seed(), 2, 5};
int bump(int n) { return values[1] += n; }
int *address() { return values; }
int apply(int(__cdecl *f)(int), int n) { return f(n); }
__declspec(dllexport) inline int extra(int i) { return i + 1; }
}

#ifdef CPP_API
namespace exchange {
int Box::shared = seed();
int Box::add(int x) const { return n + x + shared; }
int scale(int n) { return n * 2; }
double scale(double d) { return d * 3; }
} // namespace exchange
#endif

#else
extern "C" API int extra(int);
int *where = &values[1];
int(__stdcall *fn)(int) = bump;

int main() {
  if (address() != values || values[0] != 7 || values[2] != 5)
    return 1;
  if (where != values + 1 || *where != 2)
    return 2;
  if (bump(3) != 5 || fn(4) != 9 || apply(fn, 2) != 11)
    return 3;
  *where = 15;
  if (bump(1) != 16 || extra(values[1]) != 17)
    return 4;
#ifdef CPP_API
  exchange::Box b{9};
  if (b.add(1) != 17)
    return 5;
  exchange::Box::shared = 12;
  if (b.add(2) != 23 || exchange::scale(5) != 10 || exchange::scale(1.5) != 4.5)
    return 6;
#endif
  return 42;
}
#endif
