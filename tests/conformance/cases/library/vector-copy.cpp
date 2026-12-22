/* cf-test
purpose = "Copying a vector preserves its elements and produces independent storage."
clauses = ["vector.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
int main() {
    std::vector<int> first{19, 23};
    auto other = first;
    other[0] = 0;
    return first[0] + other[1];
}
