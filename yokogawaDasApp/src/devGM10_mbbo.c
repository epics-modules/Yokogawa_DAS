/* devGM10_mbbo.c */

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "alarm.h"
#include "cvtTable.h"
#include "dbDefs.h"
#include "dbAccess.h"
#include "dbEvent.h"
#include "dbScan.h"
#include "recGbl.h"
#include "recSup.h"
#include "devSup.h"
#include "link.h"
#include "callback.h"
#include "epicsExport.h"


#include "mbboRecord.h"

#include "drvGM10.h"
#include "devGM10_common.h"

/*Create the dset for devGM10_mbbo */
static long init(int pass);
static long init_record(struct mbboRecord *pgmmbbo);
/* static long get_ioint_info(); */
static long write_mbbo(struct mbboRecord *pgmmbbo);
/* Typed device support entry table, so the entries need no casts */
typedef struct {
  long		number;
  long		(*report)(int level);
  long		(*init)(int pass);
  long		(*init_record)(struct mbboRecord *prec);
  long		(*get_ioint_info)(int cmd, struct mbboRecord *prec, IOSCANPVT *ppvt);
  long		(*write_mbbo)(struct mbboRecord *prec);
} devGM10MbboDset;
devGM10MbboDset devGM10_mbbo = 
  {
    5,
    NULL,
    init,
    init_record,
    NULL,
    write_mbbo
  };
epicsExportAddress(dset,devGM10_mbbo);

struct gmmbboPvt
{
  int invalid_flag;

  char *devname;
  devqueue *dq;

  int rec_type;
  int sub_type;
};

enum { REC_MODE };

static long init(int pass)
{

  return 0;
}

  
static long init_record(struct mbboRecord *pgmmbbo)
{
  struct gmmbboPvt *dpvt;
 
  char *cmd, *arg;


  pgmmbbo->dpvt = calloc( 1, sizeof(struct gmmbboPvt));
  dpvt = pgmmbbo->dpvt;
  dpvt->invalid_flag = 1;

  gm10_parse_link( strdup(pgmmbbo->out.value.instio.string),
                    &dpvt->devname, &cmd, &arg);
  
  dpvt->dq = gm10_connect( dpvt->devname);
  if( dpvt->dq == NULL)
    return 1;

  // nothing has an arg yet
  if(arg != NULL)
    return 1;

  if( !strcmp("COMPUTE_CMD", cmd))
    {
      dpvt->rec_type = REC_MODE;
      dpvt->sub_type = MODE_COMPUTE_CMD;
    }
  else 
    return 1;

 // if it made it this far, it's okay
  dpvt->invalid_flag = 0;
 
  return(0);
}

static long write_mbbo(struct mbboRecord *pgmmbbo)
{
  struct gmmbboPvt *dpvt;

  dpvt = (struct gmmbboPvt *) pgmmbbo->dpvt;
  if( dpvt->invalid_flag)
    return 0; // maybe a different value, no idea if anyone uses it

  if( pgmmbbo->pact == TRUE) 
    {
      pgmmbbo->udf = FALSE;

      return 0;
    }

  pgmmbbo->pact = TRUE;
  
  gm10_mode_set( dpvt->dq, (dbCommon *) pgmmbbo, dpvt->sub_type, 
                  pgmmbbo->val );

  return 0;
}

