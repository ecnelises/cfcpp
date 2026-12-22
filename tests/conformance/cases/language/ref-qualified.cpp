/* cf-test
purpose = "The implicit object parameter selects ref-qualified overloads for modifiable and const xvalues."
clauses = ["over.ics.rank","over.match.funcs"]
mode = "run"
result = 42
*/
struct Value {
    constexpr int code() & { return 1; }
    constexpr int code() && { return 5; }
    constexpr int code() const & { return 12; }
    constexpr int code() const && { return 24; }
};
int main() {
    Value a;
    const Value b{};
    return a.code() + Value{}.code() + b.code() + static_cast<const Value&&>(b).code();
}
