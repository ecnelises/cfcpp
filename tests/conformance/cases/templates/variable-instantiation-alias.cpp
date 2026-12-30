/* cf-test
purpose = "Accept an alias naming the substituted object type."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
using W = int;
template<class T> T v = 42;
template W v<int>;
int main() { return v<int>; }
