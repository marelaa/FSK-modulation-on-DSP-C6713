#include <stdio.h>  /* les entrées et sorties*/
#include <math.h> /* abs()*/
#include "fsk_signal.h" /*coefficient du filtre */
#include <stdint.h>

#define PI 3.141592653589793

#define Ts 0.002
#define Fe  192000
#define f0 20000
#define  f1 21000
#define n_ech_bit 384


#define T0_CTL *(volatile unsigned int*)(0x01940000) // Registre de contrôle
#define T0_PRD *(volatile unsigned int*)(0x01940004) // Registre de période
#define T0_CNT *(volatile unsigned int*)(0x01940008) // Registre du compteur

/*prototype*/
void FSK(float *output);
void FSK_opt(float *output);

/*declaration des variables*/
float compare,compare_opt;
unsigned int compare_NOT_OK,compare_OK_opt;
unsigned int compare_OK,compare_NOT_OK_opt;
float sig[3072];
float sig_opt[3072];

int data[8] = {1,1,1,0,0,0,0,1};

void main (void)
			{

	int i;
	unsigned int start, end, overhead;
	unsigned int cycles_normal;
	unsigned int cycles_opt;
	compare_OK = 0;
	compare_OK_opt = 0;/*initialisation du compteur */
    compare_NOT_OK = 0;
    compare_NOT_OK_opt = 0;

	// 1. INITIALISATION DU CHRONOMETRE (TIMER 0)
	T0_CTL = 0x00000000; // Arrête le timer
	T0_PRD = 0xFFFFFFFF; // Période au maximum (32 bits)
    T0_CNT = 0x00000000; // Remise à zéro du compteur
	T0_CTL = 0x000002C1; // Démarre le Timer (Continu, Horloge Interne, lancement du comptage)


	start = T0_CNT;
	end = T0_CNT;
	overhead = end - start;
	start = T0_CNT;
	FSK(sig);
	end = T0_CNT;
    cycles_normal = (end - start) - overhead;
	start = T0_CNT;
	FSK_opt(sig_opt);
	end = T0_CNT;
	cycles_opt = (end - start) - overhead;


	/***** Verification ***/

	for (i=0;i<3072;i++) {
        compare = fabs(sig[i] - sig_ref[i]);

        if(compare <= 0.0001){
        	compare_OK ++ ;
        }
        else
            compare_NOT_OK ++;
    }
    printf(" Compare OK     : %d \n",compare_OK);
    printf(" Compare NOT_OK : %d \n",compare_NOT_OK);
    printf("Temps d'execution Version STANDARD :\n");
    printf(" le nombre de Cycles  : %u\n\n", cycles_normal);

    for (i=0;i<3072;i++) {
        compare_opt = abs(sig_opt[i] - sig_ref[i]);

        if(compare_opt <= 0.00000000001){
            compare_OK_opt ++ ;
        }
        else
             compare_NOT_OK_opt ++;
        }
    printf(" Compare OK     : %d \n",compare_OK_opt);
    printf(" Compare NOT_OK : %d \n",compare_NOT_OK_opt);
    printf("Temps d'execution Version optimisée :\n");
    printf(" le nombre de Cycles  : %u\n\n", cycles_opt);


}
void FSK(float *output)
{
    int i, n;
    float t;
    float f;
    int idx= 0;

    for (i = 0; i < 8; i++) {
        if (data[i] == 1)
            f = f1;
        else
            f = f0;

        for (n = 0; n < n_ech_bit; n++) {
            t = (float)n / Fe;
            output[idx] = cos(2.0f * PI * f * t);
            idx ++;
        }
    }
}

void FSK_opt(float *output)
{
    int i, j;
    float f;
    int idx = 0;
    const float inv_Fe = 1.0f / Fe;       // précalcul (très bon pour DSP)

    for (i = 0; i < 8; i++)
    {
        f = (data[i] == 1) ? f1 : f0;

        float t_base = 0.0f;              // t au début de ce bloc de 4

        for (j = 0; j < n_ech_bit; j += 4)
        {
            output[idx + j + 0] = cos(2.0f * PI * f * t_base);
            output[idx + j + 1] = cos(2.0f * PI * f * (t_base + inv_Fe));
            output[idx + j + 2] = cos(2.0f * PI * f * (t_base + 2*inv_Fe));
            output[idx + j + 3] = cos(2.0f * PI * f * (t_base + 3*inv_Fe));

            t_base += 4 * inv_Fe;         // avance de 4 échantillons
        }

        idx += n_ech_bit;
    }
}
