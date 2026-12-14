//******************************************************************************
#include "stm32f4xx.h"
#include "stm32f4xx_conf.h"
#include "discoveryf4utils.h"
//******************************************************************************

//******************************************************************************
#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"
#include "croutine.h"
#include "semphr.h"

//******************************************************************************
xTaskHandle Handle_tDefault;  	//doit être appelé dans la création de la tâche tDefault. 

const char * msg = " Veuillez insérer votre carte SVP " ;
void affichtMsg(const char* chaine) ;
typedef uint8_t   tcode  ;
typedef struct{
	uint8_t  jour ;
	uint8_t  mois ;
	uint8_t  an ;
} tdate ; // type structuré pour acquérir la date d’expiration de la carte

typedef struct{
	uint8_t  	NumCard ;
	tcode			ClefPrivee;
	tdate   	expirationDate;
} tCardInfo ; // type structuré pour acquérir les informations enregistrées dans la puce de la carte

uint8_t  	getNumCard(void); 		// fonction qui retourne le numéro de la carte
tcode 	getClefPrivee(void); 	// fonction qui retourne la clef privée de la carte
uint8_t  	getJour() ; 		// fonction qui retourne la date du jour d’expiration de la carte
uint8_t  	getMois() ; 		// fonction qui retourne la date du mois d’expiration de la carte
uint8_t  	getAn() ; 			// fonction qui retourne la date de l’an d’expiration de la carte
tcode 	Decrypt(tCardInfo * structInfo) ; // fonction de décryptage qui retourne le code à envoyer à la tâche tPinVerif
typedef enum { notValid = 0, isValid} tvalid ; // type énuméré à retourner par la fonction isValidFunc 
tvalid 	isValidFunc(tcode code); 		// fonction teste si la carte est valide
void 		rejectCard(); 				// fonction qui rejette la carte du lecteur

tcode lireCodePin(); // lecture du code PIN saisie du clavier, retourne NULL si aucun code n’est saisi. 
tvalid testConfident(tcode c1, tcode c2) ; // test de confidentialité retourne isValid si 
                                            // les deux codes sont compatibles
void TimerOn() ; // lance le timer
void TimerReset() ; // arrête et réinitialise le timer

typedef struct{
uint8_t 	solde ;
uint16_t 	RIB ; //identification bancaire
}tCompte ;

tCompte getCompteInfo() ; // retourne NULL si l’accès au serveur de la banque n’est pas réussi.
 // Sinon elle retourne l’adresse de la zone mémoire contenant les infos sur la compte.

typedef enum {extrait, solde, retrait, annuler} tOper ;  
uint8_t 	getSolde(tCompte C) ; // retourne le solde du compte C en paramètre
uint16_t 	getRIB(tCompte C) ; // retourne le RIB du compte C en paramètre
void 		updateMontant(tCompte* C, uint8_t montant) ; // met a jour le solde du compte C suite a un retrait du montant
tOper 	saisirService() ; //retourne le service choisi par le client 
uint8_t 	saisirMontant() ; // si l’opération est retrait, le client doit saisir son montant, 
                          // cette fonction retourne le montant choisi par le client
void 		imprimExtrait(uint16_t RIB) ; // permet d’imprimer un extrait de compte en passant 
						//en paramètre le champ RIB d’une structure de type tCompte 


#define STACK_SIZE_MIN	128	/* usStackDepth	- the stack size DEFINED IN WORDS.*/
void tDefault(void *pvParameters);
void tAuthentification(void *pvParameters);
void tPinVerif(void *pvParameters);
void tService(void *pvParameters);
void timerTask(void *pvParameters);
//Q-II-2*************( pts)*******************************************
xSemaphoreHandle semIsrCapt = NULL;
//Q-V-1*************( pts)*******
xSemaphoreHandle semIsrTMR =NULL;
//Q-III-2*************( pts)*******************************************
xSemaphoreHandle mutex;
//Q-II-4	***********( pts)********************
xQueueHandle QCode,QCompte;
//******************************************************************************
int main(void)
{
	NVIC_PriorityGroupConfig( NVIC_PriorityGroup_4 );
//Q-II-1*************( pts)*******************************************	
//Ce semaphore est binaire parce qu'il est utilisé dans une routine d'interruption
	//Q-II-2	***********( pts)*******************************************	
	vSemaphoreCreateBinary(semIsrCapt );
	//Q-V-1	***********( pts)*******************************************	
	vSemaphoreCreateBinary(semIsrTMR );
	//Q-II-4	***********( pts)********************
	QCode=xQueueCreate( 6, sizeof( tcode ) );
  //Q-III-1*************( pts)*******************************************
//Le traitement d'exlusivité se fait par mutex
	mutex=xSemaphoreCreateMutex();
		//Q-III-3	***********( pts)********************
	QCompte=xQueueCreate( 6, sizeof( tCompte ) );
	//Q-I-1***************(  pts)**********************************************	
	xTaskCreate( tDefault , (const signed char*)"tache par defaut", STACK_SIZE_MIN, NULL, tskIDLE_PRIORITY+1, Handle_tDefault );
	//Q-II-5*************( pts)*******************************************	
	xTaskCreate( tAuthentification  , (const signed char*)"Authentification ", STACK_SIZE_MIN, NULL, tskIDLE_PRIORITY+2, NULL );
	
//Q-III-4*************( pts)*******************************************	
	xTaskCreate( tPinVerif  , (const signed char*)"Verification du PIN ", STACK_SIZE_MIN, NULL, tskIDLE_PRIORITY+2, NULL );
	
//Q-IV-1*************( pts)*******************************************	
	xTaskCreate( tService  , (const signed char*)"Service ", STACK_SIZE_MIN, NULL, tskIDLE_PRIORITY+2, NULL );
	
//Q-V-3*************( pts)*******************************************	
	xTaskCreate( timerTask  , (const signed char*)"Timer 10s ", STACK_SIZE_MIN, NULL, tskIDLE_PRIORITY+2, NULL );
	
	vTaskStartScheduler();
}

//Q-I-2***************(  pts)**********************************************
void tDefault(void *pvParameters)
{
	for(;;)
	{affichtMsg(msg);	
		vTaskDelay(1000);
	}
}
//Q-II-6***************(  pts)**********************************************
void tAuthentification(void *pvParameters)
{tcode code;
	tCardInfo structInfo;
	for(;;)
	{xSemaphoreTake( semIsrCapt, portMAX_DELAY );
		vTaskSuspend(Handle_tDefault); 
		
		structInfo.NumCard=getNumCard();
		structInfo.ClefPrivee=getClefPrivee();
		structInfo.expirationDate.jour=getJour();
		structInfo.expirationDate.mois=getMois();
		structInfo.expirationDate.an=getAn();
		
		code=Decrypt(&structInfo);
		if(isValidFunc(code)!=notValid)
			xQueueSendToBack(QCode, &code, 100);
		else {rejectCard();
					vTaskResume(Handle_tDefault);
					}
	}
}
//Q-III-5***************(  pts)**********************************************
void tPinVerif(void *pvParameters)
{
tcode CodeI, CodeF;
	int i;
	tCompte Cmpt;
	for(;;)
	{xQueueReceive(QCode, &CodeI, portMAX_DELAY );
		TimerReset() ;
		TimerOn() ; 
		i=0;
		Cmpt.RIB=0;
		do
		{xSemaphoreTake( mutex, portMAX_DELAY );
			CodeF=lireCodePin();
			xSemaphoreGive( mutex);
			if(CodeF!=NULL)
				if(testConfident(CodeI, CodeF)!=notValid)
				{TimerReset();
				Cmpt=getCompteInfo();
				if (Cmpt.RIB!=0) xQueueSendToBack(QCompte, &Cmpt, portMAX_DELAY);
				}
				i++;
		}while ((i<3)&&(Cmpt.RIB !=0));
		if (Cmpt.RIB ==0) vTaskResume(Handle_tDefault);
	}
}
//Q-IV-5***************(  pts)**********************************************
void tService(void *pvParameters)
{tCompte Cmpt;
	tOper  O;
	for(;;)
	{xQueueReceive(QCompte, &Cmpt, portMAX_DELAY );
	TimerReset() ;
		TimerOn() ; 	
		O=saisirService() ; 
		switch(O){
			case extrait : imprimExtrait(Cmpt.RIB) ;
											break;
			case solde : Cmpt.solde=getSolde(Cmpt);
										break;
			case retrait : updateMontant(&Cmpt, saisirMontant());
											break;
			case annuler : break;
		}
			rejectCard();
			TimerReset() ;
			vTaskResume(Handle_tDefault);
		
	}
	
}
//Q-V-4***************(  pts)**********************************************
void timerTask(void *pvParameters)
{for(;;)
	{xSemaphoreTake( semIsrTMR , portMAX_DELAY );
		affichtMsg("Delais d'attente dépassé, veuillez récupérer votre carte");
		rejectCard();
		vTaskResume(Handle_tDefault);
		
	}
}
