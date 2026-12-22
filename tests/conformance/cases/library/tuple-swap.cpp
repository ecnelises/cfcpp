/* cf-test
purpose = "Member swap exchanges each element and equality compares all resulting values."
clauses = ["tuple.swap","tuple.rel"]
mode = "run"
result = 42
*/
#include <tuple>
int main() {
    auto x=std::make_tuple(1,2);
    std::tuple y{3,4};
    x.swap(y);
    return (x==std::make_tuple(3,4) && y==std::make_tuple(1,2)) ? 42 : 0;
}
