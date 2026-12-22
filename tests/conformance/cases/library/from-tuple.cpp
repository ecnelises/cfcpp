/* cf-test
purpose = "make_from_tuple initializes a destination class directly from the tuple elements."
clauses = ["tuple.apply"]
mode = "run"
result = 42
*/
#include <tuple>
struct Sum {
    int result;
    constexpr Sum(int x,long y) : result(x+y) {}
};
int main() {
    return std::make_from_tuple<Sum>(std::make_tuple(13,29L)).result;
}
