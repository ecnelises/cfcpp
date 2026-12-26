/* cf-test
purpose = "Semantic template bodies support local variable declarations of injected-class-name type, const/mutable lvalue and forwarding references, and pointers."
clauses = ["module.interface", "dcl.ref", "dcl.ptr", "temp.local"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_locals.cppm"]
*/
import semantic_locals;

constexpr int check_all() {
  Counter<int> c{4};
  Counter<int> prev = c.bump_and_prev(5); // prev=4, c=10
  int r = c.read_via_refs();              // 20
  int m = mutate_via_local<int>(3, 4);    // 9
  int s = ref_ptr_scalars<int>(5);        // 9
  // prev=4, r=20, m=9, s=9 -> 42
  return prev.v + r + m + s;
}

static_assert(check_all() == 42);

int main() { return check_all(); }
