/* gmjobs_local.h and the loader, as plain C99 */
#include "gmjobs_local.h"

#include <stdio.h>

static int fails;
#define CHECK(x) do { if (!(x)) { fails++; printf("FAIL line %d: %s\n", __LINE__, #x); } } while (0)

struct work { int steps, parts, finished, game; gmjobs_data out; const gmjobs_table* t; };

static void GMJOBS_CALL part(gmjobs_ctx* c, uint32_t i, void* u)
{
    struct work* w = (struct work*)u;
    ((int*)w->t->data_pointer(w->out))[i] = (int)(i * i);
    w->parts++;
    (void)c;
}
static gmjobs_step GMJOBS_CALL step(gmjobs_ctx* c, void* u)
{
    struct work* w = (struct work*)u;
    switch (w->steps++)
    {
    case 0: w->out = w->t->data_create(100 * sizeof(int)); w->t->parallel(c, 100, part); return GMJOBS_PARALLEL;
    case 1: w->t->set_progress(c, 0.5); return GMJOBS_MORE;
    default: w->t->set_result(c, w->out); w->t->data_release(w->out); return GMJOBS_DONE;
    }
}
static gmjobs_step GMJOBS_CALL broken(gmjobs_ctx* c, void* u) { ((struct work*)u)->t->set_error(c, "no"); return GMJOBS_FAILED; }
static void GMJOBS_CALL finish(gmjobs_id id, int status, void* u) { (void)id; (void)status; ((struct work*)u)->finished++; }
static void GMJOBS_CALL game(gmjobs_id id, int status, void* u) { (void)id; (void)status; ((struct work*)u)->game++; }

int main(void)
{
    struct work a = {0}, b = {0}, x = {0};
    gmjobs_desc d = GMJOBS_DESC_INIT;
    const gmjobs_table* t;
    gmjobs_id ja, jb, jx;
    gmjobs_data r;
    int i;
    CHECK(gmjobs_api() == NULL); /* no GMJobs in this program */
    t = gmjobs_local_api();
    a.t = b.t = x.t = t;
    d.step = step; d.finish = finish; d.game_finish = game; d.user = &a;
    ja = t->submit(&d);
    d.user = &b; d.after = &ja; d.after_count = 1;
    jb = t->submit(&d);
    d.user = &x; d.step = broken; d.after = NULL; d.after_count = 0;
    jx = t->submit(&d);
    CHECK(ja && jb && jx && t->status(jb) == GMJOBS_STATUS_QUEUED && t->worker_count() == 0);
    CHECK(t->wait(jb, -1) == GMJOBS_STATUS_DONE && t->status(ja) == GMJOBS_STATUS_DONE);
    CHECK(a.parts == 100 && b.parts == 100 && a.finished == 1 && a.game == 0);
    r = t->job_result(ja);
    CHECK(t->data_size(r) == 100 * sizeof(int) && ((int*)t->data_pointer(r))[9] == 81);
    t->data_release(r);
    for (i = 0; i < 10; i++) gmjobs_local_frame(4);
    CHECK(x.finished == 1 && a.game == 1 && b.game == 1 && x.game == 1 && t->status(ja) == 0);
    d.user = &x; jx = t->submit(&d);
    CHECK(t->cancel(jx) == 1 && t->status(jx) == GMJOBS_STATUS_CANCELLED && x.finished == 2);
    t->destroy(jx);
    gmjobs_local_frame(1);
    CHECK(gmjobs_local_first_ == NULL && gmjobs_local_blocks_ == NULL);
    printf("local runner: %s\n", fails ? "FAILED" : "ok");
    return fails;
}
