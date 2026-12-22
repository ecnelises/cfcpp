/* cf-test
purpose = "Nested class template-ids and a pointer pattern bind without using a demangled spelling."
clauses = ["temp.deduct.type"]
mode = "run"
result = 0
*/
template<class X, class Y> struct Pair { X first; Y second; };
template<class T, class U> T read(Pair<U, Pair<T*, U>> pair) {
    return *pair.second.first;
}
int main() {
    int n = 42;
    Pair<long, Pair<int*, long>> data{4, {&n, 0}};
    return read(data) == 42 ? 0 : 1;
}
