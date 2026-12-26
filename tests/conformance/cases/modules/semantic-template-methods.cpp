/* cf-test
purpose = "Preserve simple return-expression constexpr, consteval, and inline member functions (including forward-referenced fields, method params, template params, and ternary expressions) in semantic class templates."
clauses = ["temp.mem.func", "dcl.constexpr", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_template_methods.cppm"]
*/
import semantic_template_methods;

static_assert(Scaled<int>{20}.apply(2) == 42);
static_assert(Scaled<int, 3>{10}.apply(12) == 42);
static_assert(Scaled<int>::width() == sizeof(int) * 2);
static_assert(Scaled<int, 4>::tag() == 40);
static_assert(PairBox<int>{10, 42}.max_elem() == 42);

int main() {
  Scaled<int> s{20};
  Scaled<int, 3> s3{10};
  PairBox<int> pb{10, 42};
  if (s.apply(2) != 42 || s3.apply(12) != 42 || s.doubled() != 40 ||
      Scaled<int>::width() != sizeof(int) * 2)
    return 1;
  return pb.max_elem();
}
