/* cf-test
purpose = "Deleting a complete object through a base with virtual destructor destroys both subobjects."
clauses = ["expr.delete","class.dtor"]
mode = "run"
result = 42
hosted = true
*/
int count = 0;
struct A { virtual ~A() { count = count * 10 + 2; } };
struct B : A { ~B() override { count = count * 10 + 4; } };
int main() {
    A* p = new B;
    delete p;
    return count;
}
