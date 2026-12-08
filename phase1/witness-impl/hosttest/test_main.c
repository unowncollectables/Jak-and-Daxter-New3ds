/* hosttest/test_main.c -- the file-channel gate, host form
 * (design sec 9): drives the witness through a scripted boot --
 * header, CGO bracket with stage + progress, GK payload stamps,
 * boot verdict, a flowing frame run, a MOVE window (kernel alive,
 * frames still), a STILL window, a beacon for the discovery
 * census -- and out through a clean shutdown. A checker greps
 * the produced witness file for the sec 10 readings.
 *
 * GK counter stubs: gk_switches() advances while gk_alive is set,
 * modelling a scheduler that keeps switching under a still
 * frame path (the MOVE case design 5.1 names). */
#define _DEFAULT_SOURCE /* usleep */
#include "../witness_jak.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

static volatile int gk_alive = 1;
static uint32_t gk_sw = 0;

uint32_t gk_switches(void) { if (gk_alive) gk_sw += 7; return gk_sw; }
uint32_t gk_recycles(void) { return 3; }
void gk_stats(uint32_t* s, uint32_t* t, uint32_t* e)
{ *s = 11; *t = 2; *e = 5; }
void gk_common_stats(uint32_t* u, uint32_t* f, uint32_t* l)
{ *u = 1000; *f = 4; *l = 900; }

static void* beacon_thread(void* arg)
{
  (void)arg;
  const int s = socket(AF_INET, SOCK_DGRAM, 0);
  if (s < 0) return NULL;
  struct sockaddr_in dst;
  memset(&dst, 0, sizeof(dst));
  dst.sin_family = AF_INET;
  dst.sin_port = htons(39731);
  dst.sin_addr.s_addr = inet_addr("127.0.0.1");
  const char* msg = "W2BEACON v=3 port=39731";
  for (int i = 0; i < 10; i++) {
    sendto(s, msg, strlen(msg), 0, (struct sockaddr*)&dst, sizeof(dst));
    usleep(400000);
  }
  close(s);
  return NULL;
}

int main(void)
{
  pthread_t bt;
  pthread_create(&bt, NULL, beacon_thread, NULL);

  JakWitnessInit(69);
  JakWitnessStamp(JAK_WP_BOOT);                 /* K1 */
  usleep(300000);

  JakWitnessLoadBegin(JAK_LOAD_KERNEL_CGO);     /* K4 bracket */
  JakWitnessLoadStage(JAK_LOAD_KERNEL_CGO, "walk");
  JakWitnessLoadProgress("walk", 4, 8);
  usleep(700000);                               /* live=LOAD window */
  JakWitnessLoadEnd(JAK_LOAD_KERNEL_CGO);

  JakWitnessGKInit(4570, 3999, 509, 563004, 11496);  /* K2 */
  JakWitnessStaticsVerdict(1, 563004);               /* K3 */
  JakWitnessBootVerdict(JAK_VERDICT_DISPLAY_LINKED); /* K6 */

  /* flowing frames: the full engine waypoint skeleton. Runs
   * ~5.2 s so the sampler's 5 s flowing-heartbeat cadence emits
   * at least one live=FLOW line inside the window. */
  for (int i = 0; i < 430; i++) {
    JakWitnessStamp(JAK_WP_FRAME_BEGIN);
    JakWitnessStamp(JAK_WP_BEGINFRAME);
    JakWitnessStamp(JAK_WP_FENCE_IN);
    JakWitnessStamp(JAK_WP_FENCE_OUT);
    JakWitnessStamp(JAK_WP_RENDER_START);
    JakWitnessStamp(JAK_WP_SUBMIT);
    JakWitnessStamp(JAK_WP_RENDER_END);
    JakWitnessStamp(JAK_WP_SWAP_CALL);
    JakWitnessStamp(JAK_WP_ENDFRAME);
    JakWitnessStamp(JAK_WP_SWAP_RET);
    usleep(12000);
  }
  usleep(1300000);  /* frames still, scheduler alive: MOVE */
  gk_alive = 0;
  usleep(2400000);  /* everything still: STILL + ring dump */
  JakWitnessShutdown();
  pthread_join(bt, NULL);
  printf("test_main done\n");
  return 0;
}
