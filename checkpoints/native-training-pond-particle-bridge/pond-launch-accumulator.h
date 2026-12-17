#ifndef POND_LAUNCH_ACCUMULATOR_H
#define POND_LAUNCH_ACCUMULATOR_H

#include <math.h>
#include <stdbool.h>
#include <stdint.h>

/* Pure admission arithmetic factored from the original launch routine.
 * This does not create or render a particle. The caller supplies the
 * original field-initializer result, original local timer rate, and
 * one of the original accumulator slots (tracker-local or launcher).
 * Debit exactly once, only after a particle was actually committed;
 * allocation failure leaves the balance unchanged like the stock path.
 * Never feed an unsupported effect, NaN or an unbounded corrupt debt
 * into a render loop. Higher-than-cap rate can drain in later calls. */
static inline bool pond_launch_accrue(float *balance, float authored_num, float tick_rate)
{
    if (!balance || !isfinite(*balance) || !isfinite(authored_num) ||
        !isfinite(tick_rate) || *balance < 0.f || authored_num < 0.f ||
        tick_rate < 0.f) return false;
    const float earned=authored_num*tick_rate;
    const float next=*balance+earned;
    if (!isfinite(next) || next>=2147483648.f) return false;
    *balance=next;
    return true;
}
static inline bool pond_launch_due(float balance)
{
    return balance>=1.f&&balance<2147483648.f;
}
static inline bool pond_launch_commit_one(float *balance)
{
    if (!balance || !pond_launch_due(*balance)) return false;
    *balance-=1.f;
    return true;
}

#endif
