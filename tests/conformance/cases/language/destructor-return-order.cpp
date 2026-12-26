/* cf-test
purpose = "A return from the destructor body still destroys its locals, member array and base in order."
clauses = ["class.dtor", "stmt.return"]
mode = "run"
result = 42
*/
int trace;
struct Mark {
  int value;
  ~Mark() { trace = trace * 10 + value; }
};
struct Base {
  ~Base() { trace = trace * 10 + 1; }
};
struct Owner : Base {
  Mark parts[2] = {{2}, {3}};
  ~Owner() {
    Mark local{4};
    trace = 5;
    return;
  }
};
int main() {
  {
    Owner o;
  }
  return trace == 54321 ? 42 : 1;
}
