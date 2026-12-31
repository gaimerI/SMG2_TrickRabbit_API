#include "WalkerStateBlowDamage.h"
#include "Game/Util/ActorMovementUtil.h"
#include "Game/Util/LiveActorUtil.h"
#include "Game/Util/NerveUtil.h"
#include "RabbitUtility.h"
#include "syati.h"


namespace {
static const f32 sAirFric = 0.99f;
static const f32 sAirGravityAccel = 1.0f;
static const f32 sDamageTurnLimit = 15.0f;
static const s32 sDamageLandTime = 30;
}; // namespace

namespace NrvWalkerStateBlowDamage {
FULL_NERVE(WalkerStateBlowDamageNrvBlow, WalkerStateBlowDamage, Blow);
FULL_NERVE(WalkerStateBlowDamageNrvBlowLand, WalkerStateBlowDamage, BlowLand);
}; // namespace NrvWalkerStateBlowDamage

WalkerStateBlowDamage::WalkerStateBlowDamage(
    LiveActor *pHost, TVec3f *pDirection,
    WalkerStateBlowDamageParam *pBlowDamageParam)
    : ActorStateBase<LiveActor>("吹き飛びダメージ状態", pHost),
      mDirection(pDirection), mBlowDamageParam(pBlowDamageParam) {
  initNerve(GET_NERVE(WalkerStateBlowDamage, WalkerStateBlowDamageNrvBlow), 0);
}

void WalkerStateBlowDamage::appear() {
  ActorStateBaseInterface::appear();
  setNerve(GET_NERVE(WalkerStateBlowDamage, WalkerStateBlowDamageNrvBlow));
}

void WalkerStateBlowDamage::exeBlow() {
  if (MR::isFirstStep(this)) {
    MR::startAction(getHost(), "Damage");
  }
  MR::attenuateVelocity(getHost(), ::sAirFric);
  MR::addVelocityToGravity(getHost(), ::sAirGravityAccel);
  MR::turnDirectionDegree(getHost(), mDirection, -getHost()->mVelocity,
                          ::sDamageTurnLimit);

  if (MR::isGreaterStep(this, 5)) {
    if (MR::isBindedGround(getHost())) {
      MR::startAction(getHost(), "DamageLand");
      MR::zeroVelocity(getHost());
      setNerve(
          GET_NERVE(WalkerStateBlowDamage, WalkerStateBlowDamageNrvBlowLand));
    }
  }
}

void WalkerStateBlowDamage::exeBlowLand() {
  if (MR::isGreaterStep(this, ::sDamageLandTime)) {
    kill();
  }
}
