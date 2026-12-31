#include "RabbitStateCaught.h"
#include "Game/LiveActor/ModelObj.h"
#include "Game/Util/ActorMovementUtil.h"
#include "Game/Util/DemoUtil.h"
#include "Game/Util/LiveActorUtil.h"
#include "Game/Util/MtxUtil.h"
#include "Game/Util/NerveUtil.h"
#include "Game/Util/ObjUtil.h"
#include "Game/Util/PlayerUtil.h"
#include "Game/Util/SoundUtil.h"
#include "Game/Util/TalkUtil.h"
#include "RabbitUtility.h"
#include "syati.h"

namespace {
// static const f32 sGravityAccel = _;
// static const f32 sBodyRadius = _;
static const s32 sMarioPoseBlendTime = 5;
static const s32 sCaughtLandStartTime = 20;
// static const s32 sCaughtEventTime = _;
static const f32 sCaughtJumpPower = 20.0f;
static const f32 sCaughtGravityAccel = 1.0f;
static const f32 sCaughtAirFreq = 0.99f;
}; // namespace

namespace NrvRabbitStateCaught {
FULL_NERVE(RabbitStateCaughtNrvTryStartDemo, RabbitStateCaught, TryStartDemo);
FULL_NERVE(RabbitStateCaughtNrvCaught, RabbitStateCaught, Caught);
FULL_NERVE(RabbitStateCaughtNrvCaughtLand, RabbitStateCaught, CaughtLand);
FULL_NERVE(RabbitStateCaughtNrvCaughtEvent, RabbitStateCaught, CaughtEvent);
}; // namespace NrvRabbitStateCaught

RabbitStateCaught::RabbitStateCaught(LiveActor *pHost,
                                     TalkMessageCtrl *pTalkCtrl)
    : ActorStateBase("うさぎ捕まり状態", pHost),
      mCaughtStartMarioQuat(0.0f, 0.0f, 0.0f, 1.0f),
      mCaughtStartMarioTrans(0.0f, 0.0f, 0.0f), mTalkCtrl(pTalkCtrl),
      mPowerStarModel(), mUsePowerStarModel(true) {
  mCaughtLandMarioBaseMtx.identity();
}

void RabbitStateCaught::unusePowerStarModel() { mUsePowerStarModel = false; }

void RabbitStateCaught::init() {
  initNerve(GET_NERVE(RabbitStateCaught, RabbitStateCaughtNrvCaught), 0);

  if (mUsePowerStarModel) {
    mPowerStarModel = MR::createPowerStarDemoModel(
        getHost(), "パワースターデモモデル", mCaughtLandMarioBaseMtx);
    mPowerStarModel->initWithoutIter();
    MR::invalidateClipping(mPowerStarModel);
    mPowerStarModel->makeActorDead();
  }
}

void RabbitStateCaught::appear() {
  ActorStateBaseInterface::appear();

  MR::requestStartDemoMarioPuppetable(
      this, getHost(), "捕まり",
      GET_NERVE(RabbitStateCaught, RabbitStateCaughtNrvCaught),
      GET_NERVE(RabbitStateCaught, RabbitStateCaughtNrvTryStartDemo));
}

void RabbitStateCaught::control() {}

void RabbitStateCaught::exeTryStartDemo() {}

void RabbitStateCaught::exeCaught() {
  if (MR::isFirstStep(this)) {
    MR::startAction(getHost(), "Caught");
    MR::startBckPlayer("Catch", nullptr);
    MR::zeroVelocity(getHost());
    MR::startSound(getHost(), "SE_SM_RABBIT_CAUGHT");
    setCaughtStartMarioPose();
  }

  if (!MR::isBindedGround(getHost())) {
    MR::addVelocityToGravity(getHost(), ::sCaughtGravityAccel);
  }

  MR::attenuateVelocity(getHost(), ::sCaughtAirFreq);
  blendBaseMatrixToMario(MR::calcNerveRate(this, ::sMarioPoseBlendTime));

  if (MR::isStep(this, ::sMarioPoseBlendTime)) {
    MR::setVelocityJump(getHost(), ::sCaughtJumpPower);
  }

  if (MR::isGreaterEqualStep(this, ::sCaughtLandStartTime) &&
      MR::isBindedGround(getHost())) {
    MR::zeroVelocity(getHost());
    setNerve(GET_NERVE(RabbitStateCaught, RabbitStateCaughtNrvCaughtLand));
  }
}

void RabbitStateCaught::exeCaughtLand() {
  TMtx34f baseMtx;

  if (MR::isFirstStep(this)) {
    baseMtx.set(getHost()->getBaseMtx());
    MR::setPlayerBaseMtx(baseMtx);
    mCaughtLandMarioBaseMtx.set(baseMtx);

    if (mPowerStarModel != nullptr) {
      mPowerStarModel->appear();
      MR::requestMovementOn(mPowerStarModel);
      MR::startAction(mPowerStarModel, "TrickRabbitLand");
    }

    MR::startAction(getHost(), "CaughtLand");
    MR::startBckPlayer("CatchLand", nullptr);
  }

  MR::startLevelSound(getHost(), "SE_SM_LV_RABBIT_STRUGGLE");

  if (MR::isBckStopped(getHost())) {
    if (mTalkCtrl == nullptr) {
      kill();
    } else {
      setNerve(GET_NERVE(RabbitStateCaught, RabbitStateCaughtNrvCaughtEvent));
    }
  }
}

void RabbitStateCaught::exeCaughtEvent() {
  if (MR::isFirstStep(this)) {
    MR::startAction(getHost(), "CaughtWait");
    MR::startBckPlayer("CatchWait", nullptr);

    if (mPowerStarModel != nullptr) {
      MR::requestMovementOn(mPowerStarModel);
      MR::startAction(mPowerStarModel, "TrickRabbitWait");
    }
  }

  MR::startLevelSound(getHost(), "SE_SM_LV_RABBIT_STRUGGLE");

  if (MR::tryTalkForceWithoutDemoMarioPuppetableAtEnd(mTalkCtrl)) {
    if (mPowerStarModel != nullptr) {
      mPowerStarModel->kill();
    }

    kill();
  }
}

void RabbitStateCaught::setCaughtStartMarioPose() {
  TPos3f baseMtx(MR::getPlayerDemoActor()->getBaseMtx());
  baseMtx.getQuat(mCaughtStartMarioQuat);
  baseMtx.getTrans(mCaughtStartMarioTrans);
}

void RabbitStateCaught::blendBaseMatrixToMario(f32 blendRate) const {
  TMtx34f baseMtx;
  TMtx34f finalBaseMtx;

  if (blendRate >= 1.0f) {
    finalBaseMtx.set(getHost()->getBaseMtx());
    MR::setPlayerBaseMtx(finalBaseMtx);
  } else {
    baseMtx.identity();
    MR::blendMtx(MR::getPlayerBaseMtx(), getHost()->getBaseMtx(), blendRate,
                 baseMtx);
    MR::setPlayerBaseMtx(baseMtx);
  }
}
