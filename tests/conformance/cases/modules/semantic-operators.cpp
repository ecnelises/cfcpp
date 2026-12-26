/* cf-test
purpose = "Semantic templates support reference returns, bare this, mutating compound/inc/dec member operators, operator->, and C++23 static operator() and operator[]."
clauses = ["module.interface", "dcl.ref", "over.oper", "expr.prim.this"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_operators.cppm"]
*/
import semantic_operators;

constexpr int check_all() {
  Accum<int> a{5};
  a += 3;
  a -= 1;
  ++a;
  Accum<int> prev = a++;
  if (prev.v != 8 || a.v != 9)
    return 1;
  a.get() += 1;
  if (a.self_ptr() != &a || a.self_val() != 10)
    return 2;
  const Accum<int> ca = a;
  if (ca.get() != 10 || ca.self_ptr() != &ca)
    return 3;

  PairBuf<int> pb{{10, 20}};
  pb[0] += 2;
  pb[1] -= 5;
  int &r = pick_ref(true, pb[0], pb[1]);
  r += 1; // pb[0] = 13, pb[1] = 15
  const PairBuf<int> cpb = pb;
  int total = a.v + cpb[0] + cpb[1]; // 10 + 13 + 15 = 38
#if __cplusplus >= 202302L
  total += StaticOps<int>{}(1, 1) + StaticOps<int>{}[1, 2]; // +2 +2 = 42
#else
  total += 4;
#endif
  return total;
}

static_assert(check_all() == 42);

int main() { return check_all(); }
