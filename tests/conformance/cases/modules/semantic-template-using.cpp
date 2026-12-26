/* cf-test
purpose = "Support class-scope using-declarations in semantic class templates"
clauses = ["module.interface", "namespace.udecl", "class.inhctor.init"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_template_using.cppm"]
*/
import semantic_template_using;

using Elem = Derived<int>::value_type;
static_assert(sizeof(Elem) == sizeof(int));

enum class Color { red = 42 };
struct Paint {
  enum { red = 42 };
};
static_assert(NamedValue<Color>::red == Color::red);
static_assert(NamedValue<Paint>::red == 42);

constexpr Derived<int> d1(10);
static_assert(d1.x == 13);
static_assert(d1.read() == 13);
static_assert(d1.read(29) == 42);
static_assert(d1.calc(5) == 18);
static_assert(d1.calc(5, 7) == 25);

int main() {
  Derived<int> d(2, 4);
  Wrap<Base<int>> w{Base<int>(10, 5)};
  return (d.x == 6 && d.read() == 6 && d.calc(4) == 10 && d.calc(1, 2) == 9 &&
          w.x == 15 && w.read() == 15)
             ? 0
             : 1;
}
