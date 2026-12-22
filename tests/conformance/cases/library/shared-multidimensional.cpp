/* cf-test
purpose = "Nested array factories initialize every row from the exemplar and value-initialize nested scalars when no exemplar is supplied."
clauses = ["util.smartptr.shared.create","util.smartptr.shared.obs"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
int main() {
    int row[] = {18,24};
    auto a = std::make_shared<int[][2]>(3,row);
    auto b = std::make_shared<int[2][2]>();
    a[1][0] = 0;
    return a[0][0] + a[2][1] + b[1][0];
}
