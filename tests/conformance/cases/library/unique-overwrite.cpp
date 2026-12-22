/* cf-test
purpose = "Overwrite factories permit a first write through scalar and array owners before reading the initialized value."
clauses = ["unique.ptr.create","unique.ptr.runtime.observers","unique.ptr.single.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
int main() {
    auto a = std::make_unique_for_overwrite<long[]>(3);
    auto b = std::make_unique_for_overwrite<int>();
    a[1] = 18;
    *b = 24;
    return a[1] + *b;
}
