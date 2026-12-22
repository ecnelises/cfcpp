/* cf-test
purpose = "An active error directive requires a diagnostic."
clauses = ["cpp.error"]
mode = "diagnose"
code = "E.cpp"
*/
#if 1
#error expected diagnostic // cf-fail
#endif
