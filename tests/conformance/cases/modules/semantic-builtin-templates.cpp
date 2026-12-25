/* cf-test
purpose = "Preserve multi-token builtin types (unsigned, unsigned long long, signed char, short int, long double, and dependent qualifiers/bit-fields) in alias and class templates across semantic modules."
clauses = ["temp.alias", "dcl.type.simple", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_builtin_templates.cppm"]
*/
import semantic_builtin_templates;

template <class A, class B> constexpr bool same_type = false;
template <class A> constexpr bool same_type<A, A> = true;

static_assert(same_type<UInt<1>, unsigned int>);
static_assert(same_type<UIntFull<1>, unsigned>);
static_assert(same_type<ULong<1>, unsigned long>);
static_assert(same_type<ULLong<1>, unsigned long long>);
static_assert(same_type<SChar<1>, signed char>);
static_assert(same_type<ShortInt<1>, short>);
static_assert(same_type<LDouble<1>, long double>);
static_assert(same_type<ConstULongArr<3>, const unsigned long[3]>);

static_assert(sizeof(PackedBits<3>) >= sizeof(unsigned long long));
constexpr PackedBits<3> pb{5u, 11u, 19ull};
static_assert(pb.lo + pb.hi + pb.wide + pb.tag == 42);

constexpr TagPair tp{10ul, 32};
static_assert(same_type<decltype(tp.id), unsigned long>);
static_assert(same_type<decltype(tp.value), int>);
static_assert(tp.id + tp.value == 42);

int main() {
  PackedBits<3> p{5u, 11u, 19ull};
  TagPair pair{10ul, 32};
  if (p.lo + p.hi + p.wide + p.tag != 42)
    return 1;
  return static_cast<int>(pair.id) + pair.value;
}
