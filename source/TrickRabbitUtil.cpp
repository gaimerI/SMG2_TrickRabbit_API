#include "TrickRabbitUtil.h"
#include "Game/Util/FootPrint.h"
#include "Game/Util/LiveActorUtil.h"
#include "syati.h"

namespace TrickRabbitUtil {
FootPrint *createRabbitFootPrint(LiveActor *pActor) {
  FootPrint *footPrint;

  footPrint = new FootPrint("ウサギ足跡", 64);
  footPrint->mMinPrintDistance = 100.0f;
  footPrint->setTexture(MR::getTexFromArc("RabbitFootprint.bti", pActor));
  footPrint->_2C = 0.0f;
  footPrint->_30 = 30.0f;
  footPrint->_34 = 30.0f;

  return footPrint;
}
}; // namespace TrickRabbitUtil
