/* cf-test
purpose = "print does not append a newline while println appends one."
clauses = ["print.fun"]
mode = "run"
result = 0
hosted = true
years = [23,26]
stdout = "answer=42\n"
*/
#include <print>
int main() {
    std::print("answer=");
    std::println("{}",42);
}
