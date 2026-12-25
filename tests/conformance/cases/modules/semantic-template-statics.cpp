/* cf-test
purpose = "Preserve static constexpr data members (including sizeof, sizeof..., ODR-use, access control, and CTAD) inside semantic class templates."
clauses = ["temp.class", "class.static.data", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_template_statics.cppm"]
*/
import semantic_template_statics;

static_assert(Traits<int, 2>::count == 2);
static_assert(Traits<int, 2>::bytes == 2 * sizeof(int));
static_assert(Traits<int, 2>::wide);
static_assert(!Traits<char, 3>::wide);
static_assert(PackMeta<int, double, char>::arity == 3);
static_assert(HiddenConst<int>::pub == 42);

int main() {
  const int *p = &Traits<int, 2>::count;
  HiddenConst hc{42};
  if (*p != 2 || PackMeta<int, double, char>::arity != 3)
    return 1;
  return hc.pub == 42 ? hc.v : 2;
}
