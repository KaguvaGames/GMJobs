/* Loads a client extension, then GMJobs, as GameMaker does, and lets the client find it:
 *     client_host <client library> <GMJobs library>      (full paths) */
#include <stdio.h>
#if defined(_WIN32)
#include <windows.h>
#define OPEN(p) ((void*)LoadLibraryA(p))
#define SYM(l, n) ((void*)GetProcAddress((HMODULE)(l), n))
#else
#include <dlfcn.h>
#define OPEN(p) dlopen(p, RTLD_NOW | RTLD_LOCAL)
#define SYM(l, n) dlsym(l, n)
#endif

#if defined(CLIENT_STATIC)
/* iOS: everything is linked into one program. CLIENT_STATIC 1 = with GMJobs, 0 = without */
int client_run(void);
int client_game_calls(void);
#if CLIENT_STATIC
/* the one function that GMJobs takes from GameMaker's runner on iOS: an option of the extension */
const char* extOptGetString(const char* extension, const char* option) { (void)extension; (void)option; return ""; }
#endif
int main(void)
{
    int r = client_run(), ok = r == -1;
#if CLIENT_STATIC
    double __EXT_NATIVE____jobs_frame(void);
    int i;
    for (i = 0; i < 20; i++) __EXT_NATIVE____jobs_frame();
    ok = r == 0 && client_game_calls() == 11;
#endif
    printf("%s GMJobs: %d, calls on the game's thread: %d: %s\n", CLIENT_STATIC ? "with" : "without", r, client_game_calls(), ok ? "PASS" : "FAIL");
    return !ok;
}
#else
int main(int argc, char** argv)
{
    void *client, *lib;
    int (*run)(void), (*calls)(void), i, before, r;
    double (*frame)(void);
    if (argc < 3 || !(client = OPEN(argv[1]))) { puts("FAIL: the client does not load"); return 1; }
    run = (int (*)(void))SYM(client, "client_run");
    calls = (int (*)(void))SYM(client, "client_game_calls");
    before = run();
    if (!(lib = OPEN(argv[2]))) { puts("FAIL: GMJobs does not load"); return 1; }
    frame = (double (*)(void))SYM(lib, "__EXT_NATIVE____jobs_frame");
    if (!run || !calls || !frame) { puts("FAIL: a function is missing"); return 1; }
    r = run();
    for (i = 0; i < 20; i++) frame();
    printf("without GMJobs: %d, with it: %d, calls on the game's thread: %d\n%s\n", before, r, calls(),
        before == -1 && r == 0 && calls() == 11 ? "client PASS" : "client FAIL");
    return before == -1 && r == 0 && calls() == 11 ? 0 : 1;
}
#endif
