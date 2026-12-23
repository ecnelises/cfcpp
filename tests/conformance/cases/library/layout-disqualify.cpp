/* cf-test
purpose = "Reference members, mixed access and virtual functions disqualify a layout."
clauses = ["class.prop","meta.unary.prop"]
mode = "constexpr"
*/
#include <type_traits>
struct R {
  int &ref;
};
struct Mixed {
public:
  int x;

protected:
  int y;
};
struct P {
  virtual void f() {};
};
union U {
  Mixed m;
};
static_assert(!std::is_standard_layout_v<R> &&
              !std::is_standard_layout_v<Mixed> &&
              !std::is_standard_layout_v<P> && !std::is_standard_layout_v<U>);
