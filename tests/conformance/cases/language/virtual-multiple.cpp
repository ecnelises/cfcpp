/* cf-test
purpose = "An override reached through a secondary base receives the complete object as this."
clauses = ["class.virtual","class.mi"]
mode = "run"
result = 42
*/
struct First { virtual int left() const { return 1; } };
struct Second { int bias = 2; virtual int right() const { return bias; } };
struct Child : First, Second {
    int value = 40;
    int right() const override { return value + bias; }
};
int through(const Second* b) { return b->right(); }
int main() {
    Child c;
    Second* p = &c;
    Child* n = nullptr;
    Second* q = n;
    return q == nullptr && p->Second::right() == 2 ? through(p) : 1;
}
