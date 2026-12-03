#include "trabalho3.h"
#include <math.h>
#define BRANCO 255
#define PRETO 0


void filtroImagem(Imagem3C* img, Imagem3C* bg){
    int i,j,k,l,dif=0;

    for(i=0;i<img->altura;i++)
    {
        for(j=0;j<img->largura;j++)
        {
            for(k=0;k<3;k++)
            {
                dif += abs(img->dados[k][i][j]-bg->dados[k][i][j]);

            }
            dif=dif/3; //media de diferença dos 3 canais

            if(dif>35)          //se a diferença for grande o pixel muda para preto ou para branco
            {
                for(l=0;l<3;l++)
                    img->dados[l][i][j] = BRANCO;
            }
            else
                for(l=0;l<3;l++)
                    img->dados[l][i][j] = PRETO;
            }
    }

    salvaImagem3C(img,"teste.bmp");

}

int contaVeiculos (Imagem3C* img, Imagem3C* bg, int contagem [N_TIPOS_DE_VEICULOS])
{
    int i,j,k;
    int largura_obj = 0, obj_continuo = 0;

    filtroImagem(img, bg);

    for(i = 0; i < img->altura ; i++){
        for(j = 0; j < img->largura ; j++){
            for(k = 0 ; k < 20 /*tamanho da moto*/ ; k++){
                if(img->dados[0][i][j] == BRANCO){
                    obj_continuo = 1;
                }
                else{
                    obj_continuo = 0;
                }
            }
            if(obj_continuo){
                /*magica para descobrir o tamanho do obj*/
            }

        }

    }


    return 0;

}
