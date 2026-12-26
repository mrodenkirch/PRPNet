#include "StatsUpdaterFactory.h"
#include "PrimorialStatsUpdater.h"
#include "FactorialStatsUpdater.h"
#include "MultiFactorialStatsUpdater.h"
#include "GFNStatsUpdater.h"
#include "LeylandStatsUpdater.h"
#include "LifchitzStatsUpdater.h"
#include "CullenWoodallStatsUpdater.h"
#include "FixedBKCStatsUpdater.h"
#include "FixedBNCStatsUpdater.h"
#include "SierpinskiRieselStatsUpdater.h"
#include "SophieGermainStatsUpdater.h"
#include "GenericStatsUpdater.h"
#include "CyclotomicStatsUpdater.h"
#include "CarolKyneaStatsUpdater.h"
#include "HyperCullenWoodallStatsUpdater.h"
#include "WagstaffStatsUpdater.h"
#include "DivisorStatsUpdater.h"

StatsUpdater   *StatsUpdaterFactory::GetInstance(DBInterface *dbInterface, Log *theLog, const servertype_t serverType, const bool needsDoubleCheck)
{
   StatsUpdater   *theUpdater;

   switch (serverType)
   {
      case ST_CULLENWOODALL:
         theUpdater = new CullenWoodallStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      case ST_GFN:
         theUpdater = new GFNStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      case ST_LEYLAND:
         theUpdater = new LeylandStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      case ST_LIFCHITZ:
         theUpdater = new LifchitzStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      case ST_GENERIC:
         theUpdater = new GenericStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      case ST_FACTORIAL:
         theUpdater = new FactorialStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      case ST_MULTIFACTORIAL:
         theUpdater = new MultiFactorialStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      case ST_PRIMORIAL:
         theUpdater = new PrimorialStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      case ST_SIERPINSKIRIESEL:
         theUpdater = new SierpinskiRieselStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      case ST_FIXEDBNC:
      case ST_TWIN:
      case ST_TWINANDSOPHIE:
         theUpdater = new FixedBNCStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      case ST_SOPHIEGERMAIN:
         theUpdater = new SophieGermainStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      case ST_FIXEDBKC:
         theUpdater = new FixedBKCStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;
         
      case ST_CYCLOTOMIC:
         theUpdater = new CyclotomicStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;
         
      case ST_CAROLKYNEA:
         theUpdater = new CarolKyneaStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      case ST_HYPERCW:
         theUpdater = new HyperCullenWoodallStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      case ST_WAGSTAFF:
         theUpdater = new WagstaffStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      case ST_GFNDIVISOR:
      case ST_DMDIVISOR:
         theUpdater = new DivisorStatsUpdater(dbInterface, theLog, needsDoubleCheck);
         break;

      default:
         printf("Didn't handle servertype %d\n", serverType);
         exit(0);
   }

   return theUpdater;
}
