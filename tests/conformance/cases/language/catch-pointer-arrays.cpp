/* cf-test
purpose = "Handle pointer qualification through array dimensions without losing a mismatched bound."
clauses = ["except.handle", "conv.qual"]
mode = "run"
result = 42
*/
int main() {
  int row[3] = {2, 40, 1};
  int (*p)[3] = &row;
  try {
    throw p;
  } catch (const int (*)[2]) {
    return 1;
  } catch (const int (*v)[3]) {
    return (*v)[0] + (*v)[1];
  } catch (...) {
    return 2;
  }
  return 3;
}
