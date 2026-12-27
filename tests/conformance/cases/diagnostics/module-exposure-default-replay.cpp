/* cf-test
purpose = "A default function argument can expose an internal object before a template is used."
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_default_replay;
static int key;
export template <class T>
int visible(T, int *p = &key); // cf-fail
