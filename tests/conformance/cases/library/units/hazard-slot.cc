#include <hazard_pointer>
struct Node : std::hazard_pointer_obj_base<Node> {
  int n = 42;
};
void retire(Node *p) { p->retire(); }
