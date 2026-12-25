/* cf-test
purpose = "Preserve a single element reference in a one-tuple and support iterator decrement."
clauses = ["range.zip.iterator", "range.zip.overview"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
constexpr int f(){
  int a[]{42,14}; auto z=std::views::zip(a);
  *z.begin()=std::tuple(9);
  return std::get<0>(z.back())*3;
}
static_assert(f()==42);
int main(){return f();}
