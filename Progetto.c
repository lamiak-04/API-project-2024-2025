#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <stdint.h>
#define INIT "init"
#define CHANGE "change_cost"
#define TRAVEL "travel_cost"
#define TOGGLE "toggle_air_route"
#define MAX_COMM 16
#define MAX_ESAGONI 6
#define MAX_ROTTE 5
#define INFINITO INT_MAX
#define COSTO_MAX 100
#define COSTO_MIN 1
#define MIN_V -10
#define MAX_V 10
typedef struct rotte_aeree {
	uint16_t riga;
	uint16_t colonna;
	int8_t costo_rotta;
} rotte_aeree_t;
typedef struct esagoni_vicini {
	uint16_t riga;
	uint16_t colonna;
} esagoni_vicini_t;
typedef struct esagono {
	uint16_t riga;
	uint16_t colonna;
	int8_t costo_uscita_terra;
	uint8_t num_vicini;
	uint8_t num_rotte;
	esagoni_vicini_t *esagoni_vicini;
	rotte_aeree_t *lista_rotte;
} esagono_t;
typedef struct mappa {
	esagono_t esagoni;
} mappa_t;
typedef struct nodo_singolo_heap {
	esagono_t *esagono;
	uint32_t dist_heap;
} nodo_singolo_heap_t;
typedef struct min_heap{
	nodo_singolo_heap_t *lista;
	uint32_t lung_heap;
} min_heap_t;
typedef struct blocco_algoritmo {
	uint8_t visitati;
	uint32_t distanza;
	uint32_t posizione_heap;
} blocco_algoritmo_t;
mappa_t* init(mappa_t*, uint16_t, uint16_t);
void change_cost(mappa_t*, uint16_t, uint16_t, int8_t, uint16_t, uint16_t, uint16_t);
int distEsagoni(int, int, int, int);
void calcola_esagoni_vicini(mappa_t*, int, int, uint16_t, uint16_t);
mappa_t* distruggiMappa(mappa_t*, int, int);
void toggle_air_route(mappa_t*, uint16_t, uint16_t, uint16_t, uint16_t, uint16_t, uint16_t);
void rimuoviRotta(mappa_t*, uint16_t, uint16_t, uint8_t, uint16_t);
void aggiungiRotta(mappa_t*, uint16_t, uint16_t, uint16_t, uint16_t, uint16_t);
int travel_cost(mappa_t*, uint16_t, uint16_t, uint16_t, uint16_t, uint16_t, uint16_t, blocco_algoritmo_t*, min_heap_t*);
int algoritmoPercorso(uint16_t, uint16_t, mappa_t*, uint16_t, uint16_t, uint16_t, uint16_t, blocco_algoritmo_t*, min_heap_t*);
void minHeap(nodo_singolo_heap_t*, uint16_t, uint32_t, blocco_algoritmo_t*, uint16_t);
void insertionHeap(min_heap_t*, esagono_t*, uint32_t, uint16_t, uint16_t, blocco_algoritmo_t*);
nodo_singolo_heap_t extractMinHeap(min_heap_t*, blocco_algoritmo_t*, uint16_t);
void decrementaPri(min_heap_t* , int, int, blocco_algoritmo_t* , uint16_t);

int main(int argc, char* argv[]){
	blocco_algoritmo_t *preset = NULL;
	min_heap_t *heap = NULL;
	uint16_t dim_r = 0;
	uint16_t dim_c = 0;
	mappa_t *map = NULL;
	char *comm = (char*)malloc(sizeof(char)*(MAX_COMM+1));
	if(comm){
		while(scanf("%s", comm) == 1){
				if(strcmp(comm, INIT) == 0){
					if(map){
						distruggiMappa(map, dim_r, dim_c);
						free(map);
						free(heap->lista);
						free(heap);
						free(preset);
					}
					int input1, input2;
					if(scanf("%d %d", &input1, &input2) == 2){
						uint16_t input1_tmp = (uint16_t)input1;
						uint16_t input2_tmp = (uint16_t)input2;
						map=(mappa_t*)malloc(sizeof(mappa_t)*input1_tmp*input2_tmp);
						if(map){
							preset = (blocco_algoritmo_t*)malloc(sizeof(blocco_algoritmo_t)*input1_tmp*input2_tmp);
							heap = (min_heap_t*)malloc(sizeof(min_heap_t));
							if(heap){
								heap->lung_heap = 0;
								heap->lista = (nodo_singolo_heap_t*)malloc(sizeof(nodo_singolo_heap_t)*input1_tmp*input2_tmp);
							}
							map = init(map, input2_tmp, input1_tmp);
						} else {
							printf("Errore memoria map in main\n");
						}
						dim_r = input2_tmp;
						dim_c = input1_tmp;
					}
				} else {
					if(strcmp(comm, TRAVEL) == 0){
						int input1, input2, input3, input4;
						if(scanf("%d %d %d %d", &input1, &input2, &input3, &input4) == 4){
							uint16_t input1_tmp = (uint16_t)input1;
							uint16_t input2_tmp = (uint16_t)input2;
							uint16_t input3_tmp = (uint16_t)input3;
							uint16_t input4_tmp = (uint16_t)input4;
							int costo_t = -1;
							if(map){
								if(preset && heap && heap->lista)
									costo_t = travel_cost(map, input2_tmp, input1_tmp, input4_tmp, input3_tmp, dim_r, dim_c, preset, heap);
							}
							printf("%d\n", costo_t);
						}
					} else {
						if(strcmp(comm, CHANGE) == 0){
							int input1, input2, input3, input4;
							if(scanf("%d %d %d %d", &input1, &input2, &input3, &input4) == 4){
								if(map){
									uint16_t input1_tmp = (uint16_t)input1;
									uint16_t input2_tmp = (uint16_t)input2;
									uint16_t input4_tmp = (uint16_t)input4;
									int8_t input3_tmp = (int8_t) input3;
									change_cost(map, input2_tmp, input1_tmp, input3_tmp, input4_tmp, dim_r, dim_c);
								}
								else
									printf("KO\n");
							}
						} 
						if(strcmp(comm, TOGGLE) == 0){
							int input1, input2, input3, input4;
							if(scanf("%d %d %d %d", &input1, &input2, &input3, &input4) == 4){
								if(map){
									uint16_t input1_tmp = (uint16_t)input1;
									uint16_t input2_tmp = (uint16_t)input2;
									uint16_t input3_tmp = (uint16_t)input3;
									uint16_t input4_tmp = (uint16_t)input4;
									toggle_air_route(map, input2_tmp, input1_tmp, input4_tmp, input3_tmp, dim_r, dim_c);
								}
							}
						}
					}
				}
			}
	} else {
		printf("Errore memoria comm \n");
	}
	free(comm);
	if(map){
		distruggiMappa(map, dim_r, dim_c);
		free(map);
	}
	free(preset);
	free(heap->lista);
	free(heap);
	return 0;
}

mappa_t* init(mappa_t* map, uint16_t righe, uint16_t colonne){
	for(int i=0; i<righe; i++){
		for(int j=0; j<colonne; j++){
			int idx = i*colonne+j;
			map[idx].esagoni.costo_uscita_terra = COSTO_MIN;
			map[idx].esagoni.lista_rotte = NULL;
			map[idx].esagoni.esagoni_vicini = NULL;
			map[idx].esagoni.riga = i;
			map[idx].esagoni.colonna = j;
			map[idx].esagoni.num_vicini = 0;
			map[idx].esagoni.num_rotte = 0;
		}
	}
	if(map){
		printf("OK\n");
	} else {
		printf("Errore memoria map in init\n");
	}
	return map;
}

void change_cost(mappa_t *map, uint16_t x_hex, uint16_t y_hex, int8_t v, uint16_t raggio, uint16_t dim_r, uint16_t dim_c){
	if(((x_hex >= 0 && x_hex < dim_r) && (y_hex >= 0 && y_hex < dim_c)) && raggio != 0){
		if(v >= MIN_V && v<=MAX_V){
			if(v==0){
				printf("OK\n");
				return;
			}else {
				float max = 0;
				int x_1, y_1, x_2, y_2;
				x_1 = x_hex-raggio;
				if(x_1 < 0)
					x_1 = 0;
				x_2 = x_hex +raggio-1;
				if(x_2 >= dim_r)
					x_2 = dim_r-1;
				y_1 = y_hex-raggio;
				if(y_1 <0)
					y_1 = 0;
				y_2 = y_hex+raggio-1;
				if(y_2 >= dim_c){
					y_2 = dim_c-1;
				}
				for(int i= x_1; i<=x_2; i++){
					for(int j=y_1; j<=y_2; j++){
						int dist = distEsagoni(x_hex, y_hex, i, j);
						if(dist<raggio){
							max = (float)(raggio-dist)/raggio;
							int off = (int)floor(v*max);
							int idx = i*(dim_c)+j;
							map[idx].esagoni.costo_uscita_terra = map[idx].esagoni.costo_uscita_terra + off;
							if(map[idx].esagoni.costo_uscita_terra < COSTO_MIN){
								map[idx].esagoni.costo_uscita_terra = 0;
							} else {
								if(map[idx].esagoni.costo_uscita_terra > COSTO_MAX){
									map[idx].esagoni.costo_uscita_terra = COSTO_MAX;
								}
							}
							if(map[idx].esagoni.lista_rotte){
								for(int k=0; k<map[idx].esagoni.num_rotte; k++){
									map[idx].esagoni.lista_rotte[k].costo_rotta = map[idx].esagoni.lista_rotte[k].costo_rotta + off;
									if(map[idx].esagoni.lista_rotte[k].costo_rotta < COSTO_MIN)
										map[idx].esagoni.lista_rotte[k].costo_rotta = 0;
									else {
										if(map[idx].esagoni.lista_rotte[k].costo_rotta > COSTO_MAX)
											map[idx].esagoni.lista_rotte[k].costo_rotta = COSTO_MAX;
									}
								}
							}
						}
					}
				}
			}
		} else {
			printf("KO\n");
			return;
		}
	} else {
		printf("KO\n");
		return;
	}
	printf("OK\n");
}

int distEsagoni(int x_start, int y_start, int x_dest, int y_dest){
	int x_1 = y_start - (x_start-x_start%2)/2;
	int z_1 = x_start;
	int y_1 = -x_1-z_1;
	int x_2 = y_dest - (x_dest-x_dest%2)/2;
	int z_2 = x_dest;
	int y_2 = -x_2-z_2;
	return (int)((abs(x_1-x_2)+abs(y_1-y_2)+abs(z_1-z_2))/2);
}
void calcola_esagoni_vicini(mappa_t* map, int i, int j, uint16_t righe, uint16_t col){
	int idx = i*col+j;
	if(map[idx].esagoni.esagoni_vicini)
		return;
	map[idx].esagoni.esagoni_vicini = (esagoni_vicini_t*)malloc(sizeof(esagoni_vicini_t)*MAX_ESAGONI);
	if(map[idx].esagoni.esagoni_vicini){
		map[idx].esagoni.num_vicini = 0;
		uint8_t k = 0;
		if(i%2 == 0){
			if(i-1 >= 0 && j-1 >=0) {
				map[idx].esagoni.esagoni_vicini[k].riga = i-1;
				map[idx].esagoni.esagoni_vicini[k].colonna = j-1;
				k++;
			}
			if(i-1>=0){
				map[idx].esagoni.esagoni_vicini[k].riga = i-1;
				map[idx].esagoni.esagoni_vicini[k].colonna = j;
				k++;
			}
			if(j-1>=0){
				map[idx].esagoni.esagoni_vicini[k].riga = i;
				map[idx].esagoni.esagoni_vicini[k].colonna = j-1;
				k++;
			}
			if(j+1 < col){
				map[idx].esagoni.esagoni_vicini[k].riga = i;
				map[idx].esagoni.esagoni_vicini[k].colonna = j+1;
				k++;
			}					
			if(j-1>=0 && i+1<righe){
				map[idx].esagoni.esagoni_vicini[k].riga = i+1;
				map[idx].esagoni.esagoni_vicini[k].colonna = j-1;
				k++;
			}
			if(i+1<righe){
				map[idx].esagoni.esagoni_vicini[k].riga = i+1;
				map[idx].esagoni.esagoni_vicini[k].colonna = j;
				k++;
			}
		}
		if(i%2){
			if(i-1>=0){
				map[idx].esagoni.esagoni_vicini[k].riga = i-1;
				map[idx].esagoni.esagoni_vicini[k].colonna = j;
				k++;
			}
			if(j+1<col && i-1>=0){
				map[idx].esagoni.esagoni_vicini[k].riga = i-1;
				map[idx].esagoni.esagoni_vicini[k].colonna = j+1;
				k++;
			}
			if(j-1>=0){
				map[idx].esagoni.esagoni_vicini[k].riga = i;
				map[idx].esagoni.esagoni_vicini[k].colonna = j-1;
				k++;
			}
			if(j+1<col){
				map[idx].esagoni.esagoni_vicini[k].riga = i;
				map[idx].esagoni.esagoni_vicini[k].colonna = j+1;
				k++;
			}
			if(i+1<righe){
				map[idx].esagoni.esagoni_vicini[k].riga = i+1;
				map[idx].esagoni.esagoni_vicini[k].colonna = j;
				k++;
			}
			if(j+1<col && i+1<righe){
				map[idx].esagoni.esagoni_vicini[k].riga = i+1;
				map[idx].esagoni.esagoni_vicini[k].colonna = j+1;
				k++;
			}
		}
		map[idx].esagoni.num_vicini = k;
	}
}

mappa_t* distruggiMappa(mappa_t *map, int dim_r, int dim_c){
	for(int i=0; i<dim_r; i++){
		for(int j=0; j<dim_c; j++){
			int idx = i*dim_c + j;
			free(map[idx].esagoni.esagoni_vicini);
			free(map[idx].esagoni.lista_rotte);
		}
	}
	return NULL;
}

void toggle_air_route(mappa_t *map, uint16_t x_1, uint16_t y_1, uint16_t x_2, uint16_t y_2, uint16_t righe, uint16_t col){
	if((x_1 >= 0 && x_1 <righe) && (y_1>=0 && y_1<col) && (x_2>= 0 && x_2 <righe) && (y_2>=0 && y_2<col)){
		uint8_t ok = 0;
		int idx = x_1*col+y_1;
		uint8_t i=0;
		if(map[idx].esagoni.lista_rotte){
			for(i=0; i<map[idx].esagoni.num_rotte && !ok; i++){
				if(map[idx].esagoni.lista_rotte[i].riga == x_2 && map[idx].esagoni.lista_rotte[i].colonna == y_2)
					ok = 1;
			}
			if(ok){
				rimuoviRotta(map, x_1, y_1, i, col);
				printf("OK\n");
			} else {
				if(map[idx].esagoni.num_rotte<MAX_ROTTE){
					aggiungiRotta(map, x_1, y_1, col, x_2, y_2);
					printf("OK\n");
				} else {
					printf("KO\n");
				}
			}
		} else {
			map[idx].esagoni.lista_rotte = (rotte_aeree_t*)malloc(sizeof(rotte_aeree_t)*MAX_ROTTE);
			if(map[idx].esagoni.lista_rotte){
				map[idx].esagoni.num_rotte = 0;
				aggiungiRotta(map, x_1, y_1, col, x_2, y_2);
				printf("OK\n");
			}
		}
	} else {
		printf("KO\n");
	}
}

void rimuoviRotta(mappa_t *map, uint16_t x_1, uint16_t y_1, uint8_t pos_2, uint16_t colonne){
	int idx = x_1*colonne+y_1;
	for(uint8_t i=pos_2; i<map[idx].esagoni.num_rotte-1; i++){
		map[idx].esagoni.lista_rotte[i] = map[idx].esagoni.lista_rotte[i+1];
	}
	map[idx].esagoni.num_rotte--;
}

void aggiungiRotta(mappa_t *map, uint16_t x_1, uint16_t y_1, uint16_t colonne, uint16_t x_2, uint16_t y_2){
	int idx = x_1*colonne+y_1;
	uint8_t i = map[idx].esagoni.num_rotte;
	map[idx].esagoni.lista_rotte[i].riga = x_2;
	map[idx].esagoni.lista_rotte[i].colonna = y_2;
	map[idx].esagoni.lista_rotte[i].costo_rotta = map[idx].esagoni.costo_uscita_terra;
	map[idx].esagoni.num_rotte++;
}
int travel_cost(mappa_t *map, uint16_t x_1, uint16_t y_1, uint16_t x_2, uint16_t y_2, uint16_t righe, uint16_t colonne, blocco_algoritmo_t* preset, min_heap_t *heap){
	if(((x_1 < 0 || x_1 >= righe) || (y_1 < 0 || y_1 >= colonne)) || (x_2 < 0 || x_2 >= righe) || (y_2 < 0 || y_2 >= colonne))
		return -1;
	if(x_1 == x_2 && y_1 == y_2)
		return 0;
	if(map[x_1*colonne+y_1].esagoni.costo_uscita_terra == 0)
		return -1;
	return algoritmoPercorso(righe, colonne, map, x_1, y_1, x_2, y_2, preset, heap);
}

int algoritmoPercorso(uint16_t righe, uint16_t colonne, mappa_t *map, uint16_t x_1, uint16_t y_1, uint16_t x_2, uint16_t y_2, blocco_algoritmo_t* preset, min_heap_t *heap){
	for(int i=0; i<righe*colonne; i++){
		preset[i].distanza = INFINITO;
		preset[i].visitati = 0;
		preset[i].posizione_heap = -1;
	}
	preset[x_1*colonne+y_1].distanza = 0;
	insertionHeap(heap, &map[x_1*colonne+y_1].esagoni, preset[x_1*colonne+y_1].distanza, righe, colonne, preset);
	int dist = 0;
	while(heap->lung_heap>0){
		nodo_singolo_heap_t min = extractMinHeap(heap, preset, colonne);
		if(min.esagono){
			if(min.esagono->riga == x_2 && min.esagono->colonna == y_2){
				int min_d = preset[x_2*colonne+y_2].distanza;
				heap->lung_heap = 0;
				return min_d;
			}
			int min_idx = min.esagono->riga*colonne+min.esagono->colonna;
			if(preset[min_idx].visitati == 0){
				preset[min_idx].visitati = 1;
				calcola_esagoni_vicini(map, min.esagono->riga, min.esagono->colonna, righe, colonne);
				if(map[min_idx].esagoni.costo_uscita_terra != 0){
					for(int j=0; j< map[min_idx].esagoni.num_rotte; j++){
						int riga_tmp_rotte = map[min_idx].esagoni.lista_rotte[j].riga;
						int col_tmp_rotte = map[min_idx].esagoni.lista_rotte[j].colonna;
						dist = preset[min_idx].distanza+map[min_idx].esagoni.lista_rotte[j].costo_rotta;
						int tmp_rotte_idx = riga_tmp_rotte*colonne+col_tmp_rotte;
							if(dist < preset[tmp_rotte_idx].distanza){
								preset[tmp_rotte_idx].distanza = dist;
								if(preset[tmp_rotte_idx].posizione_heap != -1)
									decrementaPri(heap, preset[tmp_rotte_idx].posizione_heap, dist, preset, colonne);
								else{
									insertionHeap(heap, &map[tmp_rotte_idx].esagoni, preset[tmp_rotte_idx].distanza, righe, colonne, preset);
								}
							}
					}
					for(int k=0; k< map[min_idx].esagoni.num_vicini; k++){
						int riga_tmp = map[min_idx].esagoni.esagoni_vicini[k].riga;
						int col_tmp = map[min_idx].esagoni.esagoni_vicini[k].colonna;
						dist = preset[min_idx].distanza + map[min_idx].esagoni.costo_uscita_terra;
						int tmp_vicini_idx = riga_tmp*colonne+col_tmp;
						if(dist < preset[tmp_vicini_idx].distanza){
							preset[tmp_vicini_idx].distanza = dist;
							if(preset[tmp_vicini_idx].posizione_heap != -1)
								decrementaPri(heap, preset[tmp_vicini_idx].posizione_heap, dist, preset, colonne);
							else
								insertionHeap(heap, &map[tmp_vicini_idx].esagoni, preset[tmp_vicini_idx].distanza, righe, colonne, preset);
						}
					}
				}
			}
		}
	}
	heap->lung_heap = 0;
	return -1;
}

void minHeap(nodo_singolo_heap_t *h, uint16_t curr, uint32_t lung, blocco_algoritmo_t* preset, uint16_t colonne) {
	int left, right, min;
	left = 2*curr+1;
	right = 2*curr+2;
	min = curr;
	if(left < lung && h[left].dist_heap < h[min].dist_heap)
		min = left;
	if(right < lung && h[right].dist_heap < h[min].dist_heap)
		min = right;
	if(min != curr){
		nodo_singolo_heap_t tmp = h[curr];
		h[curr] = h[min];
		h[min] = tmp;
		int ind_curr = h[curr].esagono->riga*colonne+ h[curr].esagono->colonna;
		int ind_min = h[min].esagono->riga*colonne+ h[min].esagono->colonna;
		preset[ind_curr].posizione_heap = curr;
		preset[ind_min].posizione_heap = min;
		minHeap(h, min, lung, preset, colonne);
	}
}

void insertionHeap(min_heap_t *heap, esagono_t *esagono, uint32_t distanza, uint16_t righe, uint16_t colonne, blocco_algoritmo_t *preset){
	int end = heap->lung_heap;
	if(end < righe*colonne){
		heap->lista[end].esagono = esagono;
		heap->lista[end].dist_heap = distanza;
		int ind_end = heap->lista[end].esagono->riga*colonne+heap->lista[end].esagono->colonna;
		preset[ind_end].posizione_heap = end;
		heap->lung_heap++;
		int exit = 0;
		while(end>0 && !exit){
			int parent = (end-1)/2;
			if(heap->lista[parent].dist_heap <= heap->lista[end].dist_heap){
				exit = 1;
			}else{
				nodo_singolo_heap_t tmp = heap->lista[end];
				heap->lista[end] = heap->lista[parent];
				heap->lista[parent] = tmp;
				int ind_end = heap->lista[end].esagono->riga*colonne+ heap->lista[end].esagono->colonna;
				int ind_parent = heap->lista[parent].esagono->riga*colonne+ heap->lista[parent].esagono->colonna;
				preset[ind_end].posizione_heap = end;
				preset[ind_parent].posizione_heap = parent;
				end = parent;
			}
		}
	}
}

nodo_singolo_heap_t extractMinHeap(min_heap_t *heap, blocco_algoritmo_t* preset, uint16_t colonne){
	nodo_singolo_heap_t min = heap->lista[0];
	int ind_min = min.esagono->riga*colonne+ min.esagono->colonna;
	preset[ind_min].posizione_heap = -1;
	heap->lung_heap--;
	heap->lista[0] = heap->lista[heap->lung_heap];
	minHeap(heap->lista, 0, heap->lung_heap, preset, colonne);	
	return min;
}

void decrementaPri(min_heap_t *heap, int indice, int distanza, blocco_algoritmo_t *preset, uint16_t colonne){
	heap->lista[indice].dist_heap = distanza;
	while(indice > 0 && heap->lista[(indice-1)/2].dist_heap > heap->lista[indice].dist_heap){
		nodo_singolo_heap_t tmp = heap->lista[(indice-1)/2];
		heap->lista[(indice-1)/2] = heap->lista[indice];
		heap->lista[indice] = tmp;
		int ind_1 = heap->lista[(indice-1)/2].esagono->riga *colonne + heap->lista[(indice-1)/2].esagono->colonna;
		int ind_2 = heap->lista[indice].esagono->riga *colonne + heap->lista[indice].esagono->colonna;
		preset[ind_1].posizione_heap = (indice-1)/2;
		preset[ind_2].posizione_heap = indice;
		indice = (indice-1)/2;
	}
}
