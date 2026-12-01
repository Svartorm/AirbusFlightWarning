/*******************************
 **** Flight Warning System ****
 *******************************/

/*---- Imports  --------------------------------------------------------------*/
/*---- Defines  --------------------------------------------------------------*/
#define FWS_ACTIVE   0
#define FWS_PASSIVE  1
#define FWS_DEAD     2

#define MSG_INF 0
#define MSG_ALE 1
#define MSG_ALA 2
#define MSG_ERR 3

#define EQ_ENG      0
#define EQ_HYD      1
#define EQ_PRES     2
#define EQ_LOAD     3
#define EQ_CAB      4
#define EQ_LG       5
#define EQ_FINFO    6


/*---- Types/Structs ---------------------------------------------------------*/
/*---- Functions -------------------------------------------------------------*/

/**
 * Check if a flight warning system is already existing.
 * If yes -> become passive 
 * if no -> become active 
 */
int check_active_fw();

/*---- Globals----------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/
