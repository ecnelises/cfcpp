/* cf-test
purpose = "Immediate-context cast, delete, fold, alignment, typeid, and bit-field errors act as substitution failures in requires-expressions and SFINAE."
clauses = ["temp.deduct", "expr.prim.req"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
#include <typeinfo>

struct S {
  int a, b;
};
struct Plain {
  int x;
};
struct Poly {
  virtual ~Poly() = default;
};
struct Sub : Poly {};
struct Incomplete;
struct Bits {
  int bf : 3;
};

template <class T>
concept ConstCastToIntPtr = requires(T x) { const_cast<int *>(x); };
template <class T>
concept ReinterpToIntPtr = requires(T x) { reinterpret_cast<int *>(x); };
template <class T>
concept DynToSub = requires(T *p) { dynamic_cast<Sub *>(p); };
template <class T>
concept StaticCastToInt = requires(T x) { static_cast<int>(x); };
template <class T>
concept Deletable = requires(T p) { delete p; };
template <class... Ts>
concept CanSum = requires(Ts... xs) { (... + xs); };
template <class T>
concept HasAlign = requires { alignof(T); };
template <class T>
concept HasTypeId = requires(T *p) { typeid(*p); };
template <class T>
concept CanAddrBf = requires(T x) { &x.bf; };
template <class T>
concept CanSizeBf = requires(T x) { sizeof(x.bf); };

static_assert(ConstCastToIntPtr<const int *>);
static_assert(!ConstCastToIntPtr<const double *>);
static_assert(ReinterpToIntPtr<double *>);
static_assert(!ReinterpToIntPtr<S>);
static_assert(DynToSub<Poly>);
static_assert(!DynToSub<Plain>);
static_assert(StaticCastToInt<double>);
static_assert(!StaticCastToInt<S>);
static_assert(Deletable<int *>);
static_assert(!Deletable<int>);
static_assert(!Deletable<void *>);
static_assert(CanSum<int, int>);
static_assert(!CanSum<>);
static_assert(HasAlign<int>);
static_assert(!HasAlign<void>);
static_assert(HasTypeId<int>);
static_assert(!HasTypeId<Incomplete>);
static_assert(!CanAddrBf<Bits>);
static_assert(!CanSizeBf<Bits>);

int main() {
  int score = 0;
  if (ConstCastToIntPtr<const int *> && !ConstCastToIntPtr<const double *>)
    score += 10;
  if (ReinterpToIntPtr<double *> && !ReinterpToIntPtr<S>)
    score += 10;
  if (DynToSub<Poly> && !DynToSub<Plain>)
    score += 10;
  if (Deletable<int *> && !Deletable<void *> && CanSum<int, int> && !CanSum<>)
    score += 12;
  return score;
}
