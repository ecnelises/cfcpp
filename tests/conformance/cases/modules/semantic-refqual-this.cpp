/* cf-test
purpose = "Semantic class templates support method and conversion ref-qualifiers (&, const &, &&, const &&) and C++23 explicit object parameters (this Self& / this const Self&)."
clauses = ["module.interface", "dcl.fct", "over.match.funcs"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_refqual_this.cppm"]
*/
import semantic_refqual_this;

constexpr int check_all() {
  QualBox<int> b{2};
  const QualBox<int> cb{2};
  int s = 0;
  s += b.pick();                // 3
  s += cb.pick();               // 4
  s += QualBox<int>{2}.pick();  // 5
  s += static_cast<int>(cb);    // 7
  s += static_cast<int>(QualBox<int>{2}); // 8
  // 3 + 4 + 5 + 7 + 8 = 27
#if __cplusplus >= 202302L
  b.mut_explicit() += 3;        // b.v = 5
  s += b.get_explicit(10);      // 15 -> 27 + 15 = 42
#else
  s += 15;
#endif
  return s;
}

static_assert(check_all() == 42);

int main() { return check_all(); }
