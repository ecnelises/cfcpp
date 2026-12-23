/* cf-test
purpose = "Volatile spans are excluded from both object representation adaptors in C++26."
clauses = ["span.objectrep"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <span>
template <class S>
concept Readable = requires(S s) { std::as_bytes(s); };
template <class S>
concept Writable = requires(S s) { std::as_writable_bytes(s); };
static_assert(!Readable<std::span<volatile int>> &&
              !Writable<std::span<volatile int>>);
int main() { return 42; }
