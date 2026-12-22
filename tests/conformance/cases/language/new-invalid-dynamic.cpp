/* cf-test
purpose = "A negative nonconstant first array bound is reported via bad_array_new_length."
clauses = ["expr.new","except.handle"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int main() {
    int n=-1;
    try {
        auto data=new long[n];
        delete[] data;
    } catch(const std::bad_array_new_length&) {
        return 42;
    }
    return 1;
}
