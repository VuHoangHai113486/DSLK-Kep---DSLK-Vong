#include<stdio.h>
#include<stdlib.h>
typedef struct    {
    	char hoten[30];
    	int masv;
    	float d1, d2, d3;
}Data;
typedef struct tagNode    {
    	Data infor;
    	struct tagNode *link;
}Node;
typedef struct    {
    	Node *pHead;  
    	Node *pTail;
    	int spt;
}LList;
/////////////////////////////////////
void initList(LList *L)
    {
    	L->pHead = NULL;
    	L->pTail = NULL;
    	L->spt = 0;
    }
/////////////////////////////////////
int emptyList(LList L)
 {
    	return (L.spt == 0); 
}
/////////////////////////////////////
void insert_Head(LList *L, Data x)
    {
    	Node *pp;
    	pp = (Node*) malloc(sizeof(Node));
    	pp->infor = x;
    	
    	if(emptyList(*L)){
    			L->pHead = pp;
    			L->pTail = pp;
    			pp->link = pp;
    		}  	
        else {
    		pp->link = L->pHead;
    		L->pHead = pp;
    		L->pTail->link = L->pHead;
    		}
    	L->spt++;
    }
    
void insert_Tail(LList *L , Data x){
    	Node *pp;
    	pp = (Node*)malloc(sizeof(Node));
    	pp->infor = x;
    	
    	if(emptyList(*L)){
    		L->pHead = pp;
    		L->pTail = pp;
    		pp->link = pp;
		}
		else{
			L->pTail->link = pp;
			L->pTail = pp;
			pp->link = L->pHead;
		}
		L->spt++;
    	
}
	
void insert_After(LList *L , Node *q , Data x){
		Node *pp;
		if(NULL == q){
			return;
		}
		else{
			pp = (Node*)malloc(sizeof(Node));
			pp->link = q->link;
			pp->infor =x;
			q->link = pp;
			if(q == L->pTail){
				L->pTail = pp;
			}
			L->spt++;		
		}
		
	}
	
	Node* tim_ma(LList L , int ma){
		Node *p = L.pHead;
		do{
			if(p->infor.masv == ma){
				return p;
			}
			p = p -> link;
		}while(p != L.pHead);
		return NULL;
	}
    
    void xoadau(LList *L){
    	Node*p = L->pHead;
    	  if(emptyList(*L)) return;
    	  else{
    	  	L->pHead = L->pHead->link;
    	  	L->pTail->link = L->pHead;
    	  	free(p);
    	  	L->spt--;
    	  	if(L->pHead == NULL) L->pTail = NULL;
		  }
	}
    
//    void chen_tang(LList *L , Data x){
//    	Node *pp = L->pHead ;
//    	Node *q;
//    	while(pp!=NULL && pp->infor.masv < x.masv){
//    		q = pp;
//    		pp = pp->link;
//		}
//		if(pp == L->pHead){
//			insert_Head(L , x);
//		}
//		else{
//			insert_After(L , q , x);
//		}
//	}
	
//	void tach(LList L , LList *L1 , LList *L2){
//		initList(L1);
//		initList(L2);
//		Node *pp = L.pHead;
//		while(pp != NULL){
//			if(pp->infor.d1 < 4 || pp->infor.d2 < 4 || pp->infor.d3 < 4){
//				insert_Head(L1 , pp->infor);
//			}
//			else{
//				insert_Head(L2, pp->infor);
//			}
//			pp=pp->link;
//		}
//	}
    
///////////////////////////////////////
void nhap(Data *x){
    printf("Nhap ma sv: ");
    scanf("%d", &(x->masv));
    if(x->masv > 0){
        printf("Nhap ho ten: ");
        scanf("%s", (x->hoten));
        printf("Nhap diem mon 1: ");
        scanf("%f", &(x->d1));
        printf("Nhap diem mon 2: ");
        scanf("%f", &(x->d2));
        printf("Nhap diem mon 3: ");
        scanf("%f", &(x->d3));
    }
}
void in(Data x){
    printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 2: %.2f\n", 
            x.hoten, x.masv, x.d1, x.d2, x.d3);
}
void processList(LList L){
	if(emptyList(L)) return;
    Node *pp = L.pHead;
    do{
    	in(pp->infor);
    	pp = pp->link;
	}while(pp != L.pHead);
}
/////////////////////////////////////////

int main(){
    LList L;
	int kt = 0;
	Data x;
	initList(&L); //tao ra 1 ds rong
	do{
	    printf("\nChuong trinh lam viec voi DSLK don SV\n");
	    printf("\n1: Them nut vao dau danh sach");
	    printf("\n2: Them nut vao cuoi danh sach");
	    printf("\n3: Them nut vao sau mot nut khac trong danh sach");
	    printf("\n4: Chen tang");
	    printf("\n5: Tach ds sv mat tu cach");
	    printf("\n9: Duyet ds");
	    printf("\n0: Thoat");
	    printf("\nMoi ban chon: ");
	    int chon;
	    scanf("%d", &chon);
	    switch(chon){
	        case 1: 
	            printf("Nhap so thông tin sv can them\n");
	            nhap(&x);
	            if(x.masv > 0) 
                	insert_Head(&L, x);
            	break;
            case 2:	
                printf("Nhap so thông tin sv can them\n");
	            nhap(&x);
	            if(x.masv > 0) 
                    insert_Tail(&L , x);
	            //..
            	break;
            case 3:{
            	int ma;
            	printf("SV");
            	scanf("%d" , &ma);
            	
            	Node *q = tim_ma(L , ma);
            	
            	if(q == NULL){
            		printf("ko co sv");
            		break;
				}
				else{
					printf("Nhap so thông tin sv can them\n");
	                nhap(&x);
	                if(x.masv > 0) {
	                	insert_After(&L , q , x);
					}
				}
	            //..
            	break;
            }
//            case 4:
//            	chen_tang(&L , x);
//            	break;
//            case 5:
//            	LList L1;
//				LList L2;
//				tach(L , &L1 , &L2);
//				processList(L1);
//				processList(L2);
//				break;	

            
            case 9: 
                processList(L);
                break;    
            case 0: 
                printf("Bye bye\n");
	            kt = 1;
	            break;
        }
	}while(kt==0); 
}
