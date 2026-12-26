/* cf-test
purpose = "Preserve partial class template specializations (pointer, const pointer, array bound, repeated parameter, and constrained) with partial ordering and nested members in semantic modules."
clauses = ["temp.deduct.partial", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_partial_spec.cppm"]
*/
import semantic_partial_spec;

static_assert(Traits<int>::rank == 0);
static_assert(Traits<int *>::rank == 1);
static_assert(Traits<const int *>::rank == 2);
static_assert(sizeof(Traits<const double *>::elem) == sizeof(double));
static_assert(Traits<int[5]>::rank == 3);
static_assert(Traits<int[5]>::size == 5);
static_assert(!Pair<int, double>::same);
static_assert(Pair<int, int>::same);
static_assert(Pair<int, int>{20, 22}.sum() == 42);
static_assert(Box<char>::kind == 0);
static_assert(Box<int>::kind == 4);

int main() {
  if (Traits<int>::rank != 0 || Traits<int *>::rank != 1 ||
      Traits<const int *>::rank != 2 || Traits<int[5]>::rank != 3 ||
      Traits<int[5]>::size != 5 || Pair<int, double>::same ||
      !Pair<int, int>::same || Box<char>::kind != 0 || Box<int>::kind != 4)
    return 1;
  Pair<int, int> p{20, 22};
  return p.sum();
}
