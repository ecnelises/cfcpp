/* cf-test
purpose = "Forward template defaults through earlier slots and the heads of enclosing template template parameters."
clauses = ["module.interface", "temp.arg.template", "temp.param", "temp.names"]
mode = "run"
result = 42
units = ["units/semantic_template_forwarding.cppm"]
*/
import semantic_template_forwarding;

template<class T> struct Local { T n; };
template<class T, template<class> class P> struct Box { P<T> data; };
int main() {
  Forward<Local> a{1};
  Forward<Local, Cell> b{2};
  Nested<Local, Box> c{{3}};
  Nested<Cell, Box> d{{4}};
  Fixed<Box> e{{32}};
  return a.n + b.item + c.data.n + d.data.item + e.data.item;
}
