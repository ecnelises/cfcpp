/* cf-test
purpose = "Sized random access inputs can produce a common zip even with a distinct input sentinel."
clauses = ["range.zip.view", "range.zip.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
int main(){
  int a[]{18,20,22}, b[]{1,3};
  auto x=std::ranges::subrange(std::counted_iterator(a,3),std::default_sentinel);
  auto z=std::views::zip(x,b);
  static_assert(std::ranges::random_access_range<decltype(z)>);
  static_assert(std::ranges::common_range<decltype(z)>);
  return z.end()-z.begin()==2 && std::get<0>(*--z.end())==20?42:0;
}
