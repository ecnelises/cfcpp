/* cf-test
purpose = "Reach a label in a sibling block without crossing any initialization."
clauses = ["stmt.label", "stmt.goto"]
mode = "run"
result = 42
*/
int main() {
  {
    goto done;
  }
  {
  done:
    return 42;
  }
}
