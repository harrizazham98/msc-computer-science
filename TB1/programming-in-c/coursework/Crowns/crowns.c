#include "crowns.h"
#define NUMREGION 256
#define VERTBAR '|'
#define IS_VERTICALBAR(ch) ((ch)==VERTBAR)

typedef struct {int unknown; int crowns; int lastRow; int lastCol;} regionStatsR2;
typedef struct {int total; int crowns; int available;} regionStatsR3;

void findGridSize(const char *str, int *nSize, int *numElements);
//rule 1
bool neigbouringCross(board* b, int row, int col);
bool neighbouringChangesCheck(board* b, int row, int col);
//rule 2
int countXonRowCol(const board* b, int index, validmarks mark, int matrix);
bool isLastEmpty(const board* b, int row, int col);
void fillIniatialValueR2(regionStatsR2* stats);
void findUnknowCrownOnRegion(board* b,regionStatsR2* stats, int row, int col);
//rule 3
bool checkNeighbour(int r1, int c1, int r2, int c2);
void fillIniatialValueR3(regionStatsR3* stats);

void test(void){
}

void findGridSize(const char *str, int *nSize, int *numElements){

   *nSize = 1;
   *numElements = 0;
   for (int i=0; *(str + i) != '\0'; i++){
      if (IS_VERTICALBAR(*(str +i))){ // not cell value?
         (*nSize)++;
      } else {
         (*numElements)++;
      }
   }
}


bool str2board(board* b, char* str){
   
   if (str[0]!='\0'){ // not empty string?
      //int lenStr = strlen(str);
      int nSize, numElements;
      
      //find NxN through 
      findGridSize(str, &nSize, &numElements);

   
      if (numElements % (nSize*2)==0){ // is it NxN?
         for (int row=0; row < nSize; row++){
            for (int col=0; col < nSize; col++){
               if (IS_VERTICALBAR(*str)){
                  str++;
               }
               b->cs[row][col].region=*str;
               str++;
               b->cs[row][col].mark=*str;
               str++;
            }
         }
         b->sze=nSize;
         return true;//correctly formed board

      } else {
         return false;// not NxN
      }
			} else {
            return false;// yes, empty string
         }
}

bool board2str(char* str, const board* b){

	if (str == NULL || b == NULL){
		return false;
	}
	int nSize = b->sze;
	//char* p = str;

	for (int row=0; row < nSize; row++){
		for (int col =0; col< nSize; col++){
			*str++ = b->cs[row][col].region;
			*str++ = b->cs[row][col].mark;
		}
		if (row != nSize-1){ //last row value?
			*str++ = VERTBAR;
		}
	}
	*str = '\0';
	return true;

}

int count_unknowns(board b){
   int nSize = b.sze, nUnknown=0;
   for (int row =0; row < nSize; row++){
      for (int col=0; col <nSize; col++){
         if (b.cs[row][col].mark==unknown){
            nUnknown++;
         }
      }
   }
   return nUnknown;
}

bool neigbouringCross(board* b, int row, int col){
   if (row >= 0 && col >=0 && b->cs[row][col].mark==unknown){
      b->cs[row][col].mark = cross;
      return true;
   } else {
      return false;
   }
}

bool neighbouringChangesCheck(board* b, int row, int col){
   bool changed = false;
   
   //horizontal
   if (neigbouringCross(b, row + 1, col)){
      changed = true;
	}

	if (neigbouringCross(b, row - 1, col)){
      changed = true;
   }
   
   //vertical
	if (neigbouringCross(b, row, col + 1)){
      changed = true;
   }

	if (neigbouringCross(b, row , col - 1)){
      changed = true;
   }
   
   //diagonal
	if (neigbouringCross(b, row + 1, col + 1)){
      changed = true;
   }

	if (neigbouringCross(b, row + 1, col - 1)){
      changed = true;
   }

	if (neigbouringCross(b, row - 1, col + 1)){
      changed = true;
   }

	if (neigbouringCross(b, row - 1, col - 1)){
      changed = true;
   }
   return changed;
}


bool rule1(board* b){

	int nSize = b->sze,nCrowns=0;
	char arrRow[MXBSIZE], arrCol[MXBSIZE], arrReg[MXBSIZE]; //save row, col, region when crown is present
   bool changedAdj = false, changedRowCol = false; // any changes?

	for (int row=0; row<nSize; row++){
		for (int col=0; col <nSize; col++){
         if(b->cs[row][col].mark==crown){// crown in the cell?
				arrRow[nCrowns]=row;
				arrCol[nCrowns]=col;
				arrReg[nCrowns]=b->cs[row][col].region;
				nCrowns++;
            changedAdj = neighbouringChangesCheck(b, row, col);// 8 cells neighbouring the crown
			}
      }
   }
   
   for (int count=0; count < nCrowns; count++){
      
      int targetRow = *(arrRow +count);
		int targetCol = *(arrCol + count);
		char targetRegion = *(arrReg + count);
		for (int row=0; row <nSize; row++){
			for (int col=0; col < nSize; col++){
				
            // is selected row, col or region present with crown?
            bool inLine = (row ==targetRow)|| (col ==targetCol)|| (b->cs[row][col].region==targetRegion);
				char m = b->cs[row][col].mark;

				if (inLine && m == unknown){ // has crown on the same row, col n region? really blank cell?
					b->cs[row][col].mark = cross;
					changedRowCol= true;
				}
			}
		}
	}
	return changedAdj || changedRowCol;
}

int countXonRowCol(const board* b, int index, validmarks mark, int matrix){
   int n=0;
   for (int m=0; m < b->sze; m++){
      //row
      if (matrix ==1 && b->cs[index][m].mark == mark){
         n++;
      } else if (matrix ==0 && b->cs[m][index].mark == mark){
         n++;
      }
   }
   return n;
}


bool isLastEmpty(const board* b, int row, int col){
   int nSize = b->sze;
   return (nSize - countXonRowCol(b, row, cross, 1) ==1) || (nSize - countXonRowCol(b, col, cross, 0))==1;
}

void fillIniatialValueR2(regionStatsR2* stats){
   for (int j=0; j < NUMREGION; j++){
         stats[j].unknown = 0;
         stats[j].crowns = 0;
         stats[j].lastRow = -1;
         stats[j].lastCol = -1;
      }
}

void findUnknowCrownOnRegion(board* b,regionStatsR2* stats, int row, int col){
   int region = b->cs[row][col].region;
   if (b->cs[row][col].mark == unknown){
      stats[region].unknown++;
      stats[region].lastRow = row;
      stats[region].lastCol = col;
   } else if (b->cs[row][col].mark == crown) {
      stats[region].crowns++;
   }
}


bool rule2(board* b){
   int nSize = b->sze;
   bool anyChange=false, roundChange;
   regionStatsR2 stats[NUMREGION];
   
   do {
      roundChange=false;
      
      //row & col
      for (int row=0; row < nSize; row++){
         for (int col=0; col < nSize; col++){
            if(b->cs[row][col].mark == unknown){ // looking for empyt cell in row or col
               if (isLastEmpty(b, row, col)){ //only 1 empty cell in either row or col
                  b->cs[row][col].mark = crown;
                  roundChange=true;
               }
            }
         }
      }

		//region
        
      fillIniatialValueR2(stats);

		for (int row=0; row < nSize; row++){
			for (int col=0; col < nSize; col++){

            findUnknowCrownOnRegion(b,stats, row, col);
			}
		}

      for (int i=0; i < NUMREGION; i++){

			if (stats[i].unknown==1 && stats[i].crowns==0){// only empty cell in that region without crown?
				b->cs[stats[i].lastRow][stats[i].lastCol].mark = crown;
				roundChange = true;
         }
      }

		if (rule1(b)){
			roundChange = true;
		}

		if (roundChange){
			anyChange = true;
      }
   }while(roundChange);


	return anyChange;
}
  
bool checkNeighbour(int r1, int c1, int r2, int c2){
   if (r1==r2 || c1==c2){
		return true;
	}

	if (abs(r1 - r2) <=1 && abs(c1 - c2) <=1 ){
		return true;
	}

	return false;

}

void fillIniatialValueR3(regionStatsR3* stats){
   for (int j=0; j < NUMREGION; j++){
         stats[j].total = 0;
         stats[j].crowns = 0;
         stats[j].available = 0;
      }
}


bool rule3(board* b){

   regionStatsR3 stats[NUMREGION];
   fillIniatialValueR3(stats);

	int nSize = b->sze;
	bool anyChange = false, roundChange;
	
   for (int row=0; row < nSize; row++){
		for (int col=0; col < nSize ; col++){
         unsigned char reg = b->cs[row][col].region;
         stats[reg].total++;
			if (b->cs[row][col].mark == crown){
            stats[reg].crowns++;
			}
		}
	}
   // repeat until finding a crown that makes the puzzle unsolvable
	do{
      roundChange = false;
		for (int row=0; row < nSize; row++){
			for (int col=0; col < nSize ; col++){
				if (b->cs[row][col].mark == unknown){
					unsigned char ownReg = b->cs[row][col].region;
               for (int i=0; i < NUMREGION; i++){
                  stats[i].available = 0;
               }
					for (int row2=0; row2 < nSize; row2++){
						for (int col2=0; col2 < nSize ; col2++){
                     // which cell would be free if crown goes here
							if (b->cs[row2][col2].mark == unknown && !checkNeighbour(row, col, row2, col2)){
								stats[b->cs[row2][col2].region].available++;
							}
						}
					}
				bool regionDies = false;

				for (int i=0; i <256 && !regionDies; i++){
               // no free cell left for this region?
					if (stats[i].total>0 && i != ownReg && stats[i].crowns==0 && stats[i].available==0){
						regionDies = true;
					}
				}
            // will crown break the puzzle?
				if (regionDies){
					b->cs[row][col].mark = cross;
					roundChange = true;
				}
				}
			}
		}

		if (roundChange){
			anyChange = true;
      }
   }while(roundChange);
	
	return anyChange;	
}


bool rule5(board* b){

	int sz = b->sze, n = 0;
	char candidate[2*MXBSIZE*MXBSIZE];
	bool found=false;

	if (sz < 4 || sz > MXBSIZE){
		return false;
	} else {
		while (!found){ //iterates until it returns the correct solution

		found = lut(sz, n,candidate);

		int region[NUMREGION] = {0};

		for (int row=0; row < sz; row++){
			int col = candidate[row] - 'A'; // get numerical col
			region[b->cs[row][col].region]++;
		}

		for (int m=0; m < NUMREGION; m++){
			if (region[m]>1){ // region contains more than 1 crown
				found = false;
         }
		}
		n++;
      }
      if (found){ // solution with one crown per region
			for (int row=0; row < sz; row++){
				int col = candidate[row] - 'A';
				b->cs[row][col].mark = crown;
			}

			return rule1(b);
		} else {
			return false;
		}
   }
}


