#include "RabbitUtility.h"
#include "Game/Util/ActorMovementUtil.h"
#include "Game/Util/LiveActorUtil.h"
#include "Game/Util/MathUtil.h"
#include "syati.h"

namespace MR {
void calcWallNormalHorizontal(TVec3f *pVec, const LiveActor *pActor) {
  const TVec3f normal = getWallNormal(pActor);
  const TVec3f *grav = &pActor->mGravity;
  MR::vecKillElement(normal, *grav, pVec);
}

void addVelocityClockwiseToDirection(LiveActor *pActor, const TVec3f &rA2,
                                     f32 a3) {
  TVec3f stack_14;
  if (normalizeOrZero(rA2, &stack_14)) {
    return;
  }

  stack_14.cross(pActor->mGravity);
  TVec3f stack_8;
  calcVelocityMoveToDirection(&stack_8, pActor, stack_14, a3);
  (pActor->mVelocity).add(stack_8);
}

void turnDirectionFromTargetDegreeG1(const LiveActor *pActor, TVec3f *pA2,
                                     const TVec3f &rA3, f32 a4) {
  TVec3f stack_8 = pActor->mTranslation - rA3;
  turnVecToVecCosOnPlane(pA2, stack_8, pActor->mGravity, cosDegree(a4));
}
}; // namespace MR
