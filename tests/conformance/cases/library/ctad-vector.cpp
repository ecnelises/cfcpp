/* cf-test
purpose = "List initialization prefers the initializer-list constructor for vector deduction."
clauses = ["vector.cons","over.match.class.deduct"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
int main() {
    std::vector v{8, 14, 20};
    return v.size() == 3 ? v[0] + v[1] + v[2] : 1;
}
