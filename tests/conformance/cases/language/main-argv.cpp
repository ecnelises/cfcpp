/* cf-test
purpose = "The argument vector ends with a null pointer and the runner-provided program name is writable."
clauses = ["basic.start.main"]
mode = "run"
result = 0
hosted = true
*/
int main(int argc, char** argv) {
    if (argc < 1 || argv == nullptr || argv[0] == nullptr || argv[argc] != nullptr) return 1;
    char old = argv[0][0];
    argv[0][0] = 'C';
    int status = argv[0][0] == 'C' ? 0 : 2;
    argv[0][0] = old;
    return status;
}
