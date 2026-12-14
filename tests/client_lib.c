/* Stands for another extension: a library of its own that uses the threads of a GMJobs it doesn't link to.
 * tests/client_host.c loads it. */
#include "gmjobs.h"

#if defined(_WIN32)
#define EXPORT __declspec(dllexport)
#else
#define EXPORT __attribute__((visibility("default")))
#endif

struct work { int calls, finished, game, status; gmjobs_data out; };
static struct work w, late;

static void GMJOBS_CALL row(gmjobs_ctx* c, uint32_t i, void* u)
{
    double* p = (double*)gmjobs_api()->data_pointer(((struct work*)u)->out);
    uint32_t k;
    for (k = 0; k < 1000; k++) p[i * 1000 + k] = (double)i * k;
    (void)c;
}
static gmjobs_step GMJOBS_CALL step(gmjobs_ctx* c, void* u)
{
    struct work* x = (struct work*)u;
    const gmjobs_table* t = gmjobs_api();
    if (x->calls++ == 0)
    {
        x->out = t->data_create(200 * 1000 * sizeof(double));
        if (!x->out) { t->set_error(c, "no memory"); return GMJOBS_FAILED; }
        t->parallel(c, 200, row);
        return GMJOBS_PARALLEL;
    }
    t->set_result(c, x->out);
    t->data_release(x->out);
    return GMJOBS_DONE;
}
static gmjobs_step GMJOBS_CALL forever(gmjobs_ctx* c, void* u) { (void)c; (void)u; return GMJOBS_MORE; }
static void GMJOBS_CALL finish(gmjobs_id id, int status, void* u) { (void)id; ((struct work*)u)->status = status; ((struct work*)u)->finished++; }
static void GMJOBS_CALL game(gmjobs_id id, int status, void* u) { (void)id; (void)status; ((struct work*)u)->game++; }

/* -1 = GMJobs is not loaded, 0 = all right, else the number of the check that failed */
EXPORT int client_run(void)
{
    const gmjobs_table* t = gmjobs_api();
    gmjobs_desc d = GMJOBS_DESC_INIT;
    gmjobs_id job, second;
    gmjobs_data r;
    const double* p;
    if (!t) return -1;
    if (t->version != GMJOBS_API_VERSION || t->struct_size < sizeof(gmjobs_table)) return 1;
    if (t->worker_count() < 1) return 2;
    d.name = "client"; d.step = step; d.finish = finish; d.game_finish = game; d.user = &w; d.flags = GMJOBS_KEEP;
    job = t->submit(&d);
    if (!job || t->wait(job, 20000) != GMJOBS_STATUS_DONE || w.finished != 1 || w.status != GMJOBS_STATUS_DONE) return 3;
    r = t->job_result(job);
    p = (const double*)t->data_pointer(r);
    if (!p || t->data_size(r) != 200 * 1000 * sizeof(double) || p[199 * 1000 + 999] != 199.0 * 999) return 4;
    t->data_release(r);
    t->destroy(job);
    d.step = forever; d.user = &late; d.after = NULL; d.priority = GMJOBS_LOW;
    second = t->submit(&d);
    if (!second || !t->cancel(second) || t->wait(second, 20000) != GMJOBS_STATUS_CANCELLED || late.status != GMJOBS_STATUS_CANCELLED) return 5;
    t->destroy(second);
    return 0;
}
/* after some frames: both game_finish calls have come */
EXPORT int client_game_calls(void) { return w.game * 10 + late.game; }
