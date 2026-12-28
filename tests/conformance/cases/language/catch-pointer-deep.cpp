/* cf-test
purpose = "Reject unsafe deep qualification conversions and allow changes through const intermediate pointers."
clauses = ["except.handle", "conv.qual"]
mode = "run"
result = 42
*/
int main() {
  int n = 42;
  int *p = &n;
  int **q = &p;
  try {
    throw &q;
  } catch (const int ***) {
    return 1;
  } catch (const int *const **) {
    return 2;
  } catch (const int *const *const *v) {
    return ***v;
  } catch (...) {
    return 3;
  }
  return 4;
}
