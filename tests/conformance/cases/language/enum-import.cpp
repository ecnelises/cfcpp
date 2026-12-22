/* cf-test
purpose = "A using-enum declaration exposes the enumerators in a block and in a class."
clauses = ["enum.udecl"]
mode = "run"
result = 0
*/
enum class State { pending, ready = 42 };
struct Labels { using enum State; };
int main() {
    using enum State;
    return pending != ready && ready == Labels::ready ? 0 : 1;
}
