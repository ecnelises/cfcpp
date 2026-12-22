/* cf-test
purpose = "Overloaded member assignment and a free operator template deduce their operands independently."
clauses = ["temp.deduct.call","basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace measure {
template<class T> struct Reading {
    T n;
    template<class U> constexpr Reading& operator=(U value) {
        n = static_cast<T>(value);
        return *this;
    }
};
template<class T> constexpr T operator+(Reading<T> r,T delta){return r.n+delta;}
}
int main() {
    measure::Reading<int> r{};
    r = 40L;
    return r + 2;
}
