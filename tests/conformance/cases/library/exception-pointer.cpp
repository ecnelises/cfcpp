/* cf-test
purpose = "An exception_ptr preserves a thrown object beyond handler exit and the last owner releases it."
clauses = ["propagation","except.throw"]
mode = "run"
result = 42
*/
#include <exception>
int live = 0;
struct Failure {
    int code;
    Failure(int c) : code(c) { ++live; }
    Failure(const Failure& other) : code(other.code) { ++live; }
    ~Failure() { --live; }
};
int main() {
    int result = 0;
    {
        std::exception_ptr p;
        try { throw Failure(42); }
        catch (...) { p = std::current_exception(); }
        if (!p || live != 1) return 1;
        auto copy = p;
        if (copy != p) return 2;
        try { std::rethrow_exception(copy); }
        catch (const Failure& f) { result = f.code; }
    }
    return live == 0 ? result : 3;
}
