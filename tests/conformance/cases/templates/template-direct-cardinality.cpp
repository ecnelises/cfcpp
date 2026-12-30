/* cf-test
purpose = "A pack size expression disambiguates a direct initializer."
clauses = ["dcl.ambig.res", "temp.variadic"]
mode = "run"
result = 42
*/
template<class... T> constexpr int size(sizeof...(T) + 40);
int main() { return size<int, long>; }
