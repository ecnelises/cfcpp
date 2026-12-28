/* cf-test
purpose = "An inner array can lose its bound through a const intermediate pointer in a handler."
clauses = ["except.handle", "conv.qual"]
mode = "run"
result = 42
*/
int main() {
  int row[3] = {2, 40, 1};
  int (*p)[3] = &row;
  try {
    throw &p;
  } catch (int (**)[2]) {
    return 1;
  } catch (int (**)[]) {
    return 2;
  } catch (int (*const *v)[]) {
    return (**v)[0] + (**v)[1];
  } catch (...) {
    return 3;
  }
  return 4;
}
