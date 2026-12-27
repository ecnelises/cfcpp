/* cf-test
purpose = "Preserve dependent type arguments in imported concepts, compound requirements, ordered overloads and explicit calls."
clauses = ["module.interface", "temp.constr.normal", "temp.constr.order", "expr.prim.req.compound", "temp.arg.type", "temp.deduct"]
mode = "run"
result = 42
units = ["units/semantic_concept_types.cppm"]
*/
import semantic_concept_types;
struct Row {
  using type = int;
  const Row *data() const { return this; }
};
struct Empty {
  using type = void;
  char data() const { return 'a'; }
};
static_assert(Indirect<int> && Indirect<void> && !Indirect<int &>);
static_assert(Readable<Row> && !Readable<Empty> && !Readable<int>);
static_assert(Data<Row> && !Data<Empty> && !Data<int>);
static_assert(rank(Row{}) == 42 && rank(1) == 1);
static_assert(width<int>() == sizeof(const int *));
int main() { return rank(Row{}); }
