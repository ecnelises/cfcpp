/* cf-test
purpose = "Advance the outer iterator after reading only the first element of each group of a generator."
clauses = ["range.chunk.overview", "range.chunk.view.input", "range.chunk.outer.iter", "range.chunk.inner.iter", "range.chunk.outer.value", "coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_chunk = 202202, __cpp_lib_generator = 202207 }
*/
#include <ranges>
#include <generator>
std::generator<int> items(){co_yield 20;co_yield -1;co_yield 22;}
int main(){
 auto v=items()|std::views::chunk(2);
 static_assert(std::ranges::input_range<decltype(v)>);
 int sum=0;
 for (auto g:v)sum+=*g.begin();
 return sum;
}
