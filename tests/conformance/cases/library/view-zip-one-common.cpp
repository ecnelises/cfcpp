/* cf-test
purpose = "A single common bidirectional base yields a common zip."
clauses = ["range.zip.iterator", "range.zip.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <list>
int main(){
   std::list<int> a{1,42};
   auto z=std::views::zip(a);
   static_assert(std::ranges::common_range<decltype(z)>);
   return std::get<0>(*--z.end());
}
