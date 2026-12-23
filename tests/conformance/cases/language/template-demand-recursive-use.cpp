/* cf-test
purpose = "Access the first two layers of a recursively growing chain of specializations."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct Node {
  T t;
  Node<T *> *next;
};
int main() {
  int i = 42;
  Node<int *> tail{&i, nullptr};
  Node<int> head{1, &tail};
  return *head.next->t;
}
