// The provider creates the array. The client has only the returned
// pointer and static element type when it calls delete[].
#ifdef DLL_TEST
#ifdef PROVIDER
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
#else
#define API
#endif

using Size = decltype(sizeof(0));
using Consumer = void (*)(void *, int);
extern "C" API void *reserve_array(Size);
extern "C" API void return_array(void *, Size, bool);
extern "C" API int enter_array();
extern "C" API void leave_array(int);
extern "C" API int exercise(Consumer);

struct Storage {
  static void operator delete(void *p) { return_array(p, 0, false); }
  static void *operator new[](Size n) { return reserve_array(n); }
  static void operator delete[](void *p, Size n) { return_array(p, n, true); }
};
struct Small : Storage {
  int id = enter_array();
  ~Small() { leave_array(id); }
};
struct alignas(16) Wide : Storage {
  int id = enter_array();
  ~Wide() { leave_array(id); }
};
struct alignas(64) Extra : Storage {
  int id = enter_array();
  ~Extra() { leave_array(id); }
};
struct Unsized {
  int id = enter_array();
  ~Unsized() { leave_array(id); }
  static void *operator new[](Size n) { return reserve_array(n); }
  static void operator delete[](void *p) { return_array(p, 0, false); }
};
struct Dynamic : Storage {
  int id = enter_array();
  virtual ~Dynamic() { leave_array(id); }
};
struct alignas(32) Aligned : Storage {
  int id = enter_array();
  virtual ~Aligned() { leave_array(id); }
};
// The deleting entry belongs to the second base. The array cookie is
// relative to the complete first element.
struct First {
  virtual int value() const = 0;
};
struct Side {
  virtual ~Side() {}
};
struct Joined : First, Side, Storage {
  int id = enter_array();
  int value() const override { return id; }
  ~Joined() override { leave_array(id); }
};
// The first element's destructor slot is in a secondary vfptr within
// a shared base. No vfptr exists for the zero-length allocation.
struct Pair : First, Side {};
struct Left : virtual Pair {};
struct Arm : virtual Pair {};
struct Diamond : Left, Arm, Storage {
  int id = enter_array();
  int value() const override { return id; }
  ~Diamond() override { leave_array(id); }
};
struct Outer : virtual Arm, Storage {
  int id = enter_array();
  int value() const override { return id; }
  ~Outer() override { leave_array(id); }
};
using VirtualRow = Outer[2];
using Block = Dynamic[2];
using Row = Small[3];
using Grid = Wide[2][3];

#ifdef PROVIDER
alignas(128) static unsigned char arena[8192];
static Size requested;
static int live, releases, error;
extern "C" API void *reserve_array(Size n) {
  requested = n;
  return arena + 256;
}
extern "C" API void return_array(void *p, Size n, bool sized) {
  if (p != arena + 256 || (sized && n != requested) || live)
    error = 1;
  ++releases;
}
extern "C" API int enter_array() { return ++live; }
extern "C" API void leave_array(int id) {
  if (id != live)
    error = 2;
  --live;
}
template <class T> bool test(Consumer consume, int kind, int count, int width) {
  live = releases = error = 0;
  T *p = new T[count];
  if (live != count * width || requested < count * sizeof(T) ||
      requested > sizeof(arena) - 256 ||
      static_cast<void *>(p) != arena + 256 + (requested - count * sizeof(T)) ||
      reinterpret_cast<Size>(p) % alignof(T) != 0)
    return false;
  consume(p, kind);
  return !live && !error && releases == 1;
}
extern "C" API int exercise(Consumer consume) {
  for (int n = 0; n <= 3; n += 3) {
    if (!test<Small>(consume, 1, n, 1))
      return 1;
    if (!test<Wide>(consume, 2, n, 1))
      return 2;
    if (!test<Extra>(consume, 3, n, 1))
      return 3;
    if (!test<Unsized>(consume, 4, n, 1))
      return 4;
    if (!test<Row>(consume, 5, n, 3))
      return 5;
    if (!test<Grid>(consume, 6, n, 6))
      return 6;
    if (!test<Dynamic>(consume, 7, n, 1))
      return 7;
    if (!test<Aligned>(consume, 8, n, 1))
      return 8;
    if (!test<Joined>(consume, 9, n, 1))
      return 9;
    if (!test<Block>(consume, 10, n, 2))
      return 10;
    if (!test<Diamond>(consume, 12, n, 1))
      return 12;
    if (!test<Outer>(consume, 13, n, 1))
      return 13;
    if (!test<VirtualRow>(consume, 14, n, 2))
      return 14;
  }
  // A nonempty virtual array reaches the deleting entry with flag 7.
  // Zero-length global deletion has a separate conformance test.
  live = releases = error = 0;
  consume(::new Dynamic[3], 11);
  if (live || releases || error)
    return 11;
  live = releases = error = 0;
  consume(::new Diamond[3], 15);
  if (live || releases || error)
    return 15;
  return 42;
}
#else
void release(void *p, int kind) {
  if (kind == 1)
    delete[] static_cast<Small *>(p);
  if (kind == 2)
    delete[] static_cast<Wide *>(p);
  if (kind == 3)
    delete[] static_cast<Extra *>(p);
  if (kind == 4)
    delete[] static_cast<Unsized *>(p);
  if (kind == 5)
    delete[] static_cast<Row *>(p);
  if (kind == 6)
    delete[] static_cast<Grid *>(p);
  if (kind == 7)
    delete[] static_cast<Dynamic *>(p);
  if (kind == 8)
    delete[] static_cast<Aligned *>(p);
  if (kind == 9)
    delete[] static_cast<Joined *>(p);
  if (kind == 10)
    delete[] static_cast<Block *>(p);
  if (kind == 11)
    ::delete[] static_cast<Dynamic *>(p);
  if (kind == 12)
    delete[] static_cast<Diamond *>(p);
  if (kind == 13)
    delete[] static_cast<Outer *>(p);
  if (kind == 14)
    delete[] static_cast<VirtualRow *>(p);
  if (kind == 15)
    ::delete[] static_cast<Diamond *>(p);
}
int main() { return exercise(release); }
#endif
