/* cf-test
purpose = "Stop at the first failed predicate and preserve the entire suffix in constant evaluation and at run time."
clauses = ["range.take.while.overview", "range.drop.while.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
using namespace std;
constexpr int check(){
  int a[] = {20,22,24,20};
  auto test = [](int n){return n < 24;};
  auto prefix=views::take_while(a,test);
  auto other=a|views::drop_while(test);
  static_assert(ranges::contiguous_range<decltype(prefix)>);
  static_assert(!ranges::sized_range<decltype(prefix)>);
  if (other.begin()!=a+2||other.end()!=a+4) return 1;
  int n=0;for(auto i : prefix) n+=i;
  return n;
}
static_assert(check()==42);
int main(){return check();}
