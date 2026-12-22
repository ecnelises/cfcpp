/* cf-test
purpose = "A definition completes a previously named specialization and inherits a default argument from the earlier declaration."
clauses = ["temp.class","temp.inst","temp.param"]
mode = "run"
result = 42
*/
template<class T, class U = T> struct Node;
using Link = Node<int>*;
template<class A, class B> struct Node {
    A x;
    B y;
};
int main() {
    Node<int> pair{19,23};
    Link p = &pair;
    return p->x + p->y;
}
