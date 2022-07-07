#include "stdlib.h"
#include "stdint.h"
#include "stdio.h"


typedef struct{
	void *l, *r;
	int size;
	int val;
}Node;

typedef struct{
	Node* root;
}AVL;


int getBalance(Node* n){
	int l = (n->l == NULL)? 0 : ((Node*)n->l)->size;
	int r = (n->r == NULL)? 0 : ((Node*)n->r)->size;
	return l - r;
}

int recalcSize(Node* n){
	int l = (n->l == NULL)? 0 : ((Node*)n->l)->size;
	int r = (n->r == NULL)? 0 : ((Node*)n->r)->size;
	return l + r;
}


void insertAVL(AVL* t, int x){
	if(t->root == NULL){
		t->root       = malloc(sizeof(Node));
		t->root->l    = NULL;
		t->root->r    = NULL;
		t->root->size = 1;
		t->root->val  = x;
	}else{
		Node* path[128];	// This should be much larger than is necessary
		Node* head = t->root;
		int   cont = 1, depth = 0;
		while(cont){
			path[depth] = head;
			depth++;
			if      (x == head->val){
				return;
			}else if(x <  head->val){
				if(head->l == NULL){
					cont = 0;
				}else{
					head = head->l;
				}
			}else{
				if(head->r == NULL){
					cont = 0;
				}else{
					head = head->r;
				}
			}
		}
		Node* n = malloc(sizeof(Node));
		n->l    = NULL;
		n->r    = NULL;
		n->size = 1;
		n->val  = x;
		path[depth] = n;
		if(x < head->val){
			head->l = n;
		}else{
			head->r = n;
		}
		
		for(int i = depth-1; i >= 0; i--){
			path[i]->size++;
			if(i+1 < depth){
				if      (getBalance(path[i]) < -1){
					Node* a = path[i];
					Node* b = path[i+1];
					Node* c = path[i+2];
					Node* p = a;
					if(getBalance(path[i+1]) >  0){
						b->l    = c->r;
						c->r    = b;
						a->r    = c;
						a->r    = c->l;
						c->l    = a;
						p       = c;
					}else{
						a->r    = b->l;
						b->l    = a;
						p       = b;
					}
					a->size = recalcSize(a);
					b->size = recalcSize(b);
					c->size = recalcSize(c);
					if(i > 0){
						if     (path[i-1]->l == a) path[i-1]->l = p;
						else if(path[i-1]->r == a) path[i-1]->r = p;
					}else{
						t->root = c;
					}
				}else if(getBalance(path[i]) >  1){
					Node* a = path[i];
					Node* b = path[i+1];
					Node* c = path[i+2];
					Node* p = a;
					if(getBalance(path[i+1]) <  0){
						b->r    = c->l;
						c->l    = b;
						a->l    = c;
						a->l    = c->r;
						c->r    = a;
						p       = c;
					}else{
						a->l    = b->r;
						b->r    = a;
						p       = b;
					}
					a->size = recalcSize(a);
					b->size = recalcSize(b);
					c->size = recalcSize(c);
					if(i > 0){
						if     (path[i-1]->l == a) path[i-1]->l = p;
						else if(path[i-1]->r == a) path[i-1]->r = p;
					}else{
						t->root = c;
					}
				}
			}
		}
	}
}


void leftpad(int pad){
	for(int i = 0; i < pad; i++) printf("  ");
}

void printNode(Node* n, int pad){
	leftpad(pad);
	if(n == NULL){ printf("NIL\n"); return; }
	printf("%i %i (%i)\n", n->val, n->size, getBalance(n));
	if(n->l != NULL){
		leftpad(pad); printf("L:\n");
		printNode(n->l, pad+1);
	}
	if(n->r != NULL){
		leftpad(pad); printf("R:\n");
		printNode(n->r, pad+1);
	}
}




int main(){
	AVL avl;
	for(int i = 0; i < 16; i++){
		int x = (i * 7) % 16;
		printf("-> %i\n", x);
		insertAVL(&avl, x);
		printNode(avl.root, 0);
		printf("=======================\n");
	}
}
