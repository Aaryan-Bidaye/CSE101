#include "List.h"
#include <stdio.h>
#include <stdlib.h>

// private node type
typedef struct Node {

	ListElement data;
	struct Node* prev;
	struct Node* next;

} Node;


// private QueueObj type
struct ListObj{

	Node* front;
	Node* back;
	Node* cursor;
	int cursorIndex;
	int length; 

} ListObj;


// my helpers 


static Node* newNode(ListElement x) {

	Node* n = (Node*)malloc(sizeof(Node));

	if(!n){

		fprintf(stderr, "Out of memory in newNode()\n"); 
		exit(EXIT_FAILURE);
	}

	n->data = x;
	n->prev = NULL;
	n->next = NULL;
	return n;

}




// Construuuctors Destructors



//new list

List newList(void) { 

	List L = malloc(sizeof(ListObj));
	
	if(L == NULL){

		fprintf(stderr, "Out of memory in newList()\n");
		exit(EXIT_FAILURE);

	}
	
	L->front  = NULL;
	
	L->back   = NULL;
	
	L->cursor = NULL;
	
	L->cursorIndex  = -1;   // cursor undefined
	
	L->length    = 0;
	
	return L;
}

// free list 
void freeList(List* pL) {
	
	if (pL == NULL || *pL == NULL) {

		return;

	}

	List L = *pL;

    
        Node* cur = L->front;

	while (cur) {

		Node* nxt = cur->next;
		free(cur);
		cur = nxt;

	}

	free(L);
	    
       *pL = NULL;

}


// get legnth 
int length(List L){
	return(L-> length); 
}




//get cursor position. precondition cursor index must be defined i.e. not null
int position(List L){

	if(L->cursor == NULL){

		return -1;
	}

	return(L->cursorIndex);
}


// front()
// Returns front element. Pre: length()>0
ListElement front(List L){

	if(length(L) <= 0 ){

		fprintf(stderr, "List Error: front() on empty list\n");
		exit(EXIT_FAILURE);

	}

	return(L->front->data);
}





// back()
// Returns back element. Pre: length()>0
ListElement back(List L){

	if(length(L) <= 0){

		fprintf(stderr, "List Error: back() on empty list\n");
		exit(EXIT_FAILURE);;

	}

	return (L->back->data);
}


// get()
// Returns cursor element. Pre: length()>0, position()>=0
ListElement get(List L){

	if(length(L) <= 0 || position(L) < 0){

		fprintf(stderr, "List Error: get() preconditions not met\n");
		exit(EXIT_FAILURE);

	}


	return (L->cursor->data);

}


// equals()
// Returns true if A and B are the same integer sequence, false otherwise. The
// cursor is not altered in either List.
bool equals(List A, List B){


	if(length(A) != length(B)){

		return false;

	}
	
	Node* cur_a = A->front;

	Node* cur_b = B->front;


	while(cur_a != NULL && cur_b != NULL){
	
		if(cur_a->data != cur_b->data){

			return false; 
			cur_a = cur_a->next;
			cur_b = cur_b->next;

		}

		cur_a = cur_a->next;
		cur_b = cur_b->next;	
	}
	return true; 
}


// clear()
// Resets L to its original empty state.
void clear(List L){
	Node* cur = L->front;
	
	while (cur) {

		Node* nxt = cur->next;
		free(cur);
		cur = nxt;

	}

	L->front = L->back = NULL;
	L->cursor = NULL;
	L->cursorIndex = -1;
	L->length = 0;
	
}

// set()
// Overwrites the cursor element’s data with x. Pre: length()>0, position()>=0
void set(List L, ListElement x){

	if(length(L) <= 0  || position(L) < 0){

		fprintf(stderr, "List Error: set() preconditions not met\n");
		exit(EXIT_FAILURE);

	}


	L->cursor->data = x;

}


// moveFront()
// If L is non-empty, places the cursor under the front element, otherwise does
// nothing.
void moveFront(List L){

	if(L->front == NULL){

		return;

	}

	L->cursor = L->front;
	L->cursorIndex = 0;
}


// moveBack()
// If List is non-empty, places the cursor under the back element, otherwise
// does nothing.
void moveBack(List L){

	if(L->back == NULL){

		return;

	}	

	L->cursor = L->back;
	L->cursorIndex = length(L) -1;
}


// movePrev()
// If cursor is defined and not at front, moves cursor one step toward front of
// L, if cursor is defined and at front, cursor becomes undefined, if cursor is
// undefined does nothing.
void movePrev(List L){

	if(L->cursor == NULL){

		return;

	}

	if(L->cursor==L->front){

		L->cursor=NULL;
		L->cursorIndex = -1;

	}else{

		L->cursor = L->cursor->prev;
		L->cursorIndex--;

	}
}
// moveNext()
// If cursor is defined and not at back, moves cursor one step toward back of
// L, if cursor is defined and at back, cursor becomes undefined, if cursor is
// undefined does nothing.
void moveNext(List L){

	if(L->cursor == NULL){

		return;

	}

	if(L->cursor == L->back){

		L->cursor = NULL;
		L->cursorIndex = -1;

	} else {

		L->cursor = L->cursor->next;
		L->cursorIndex++;

	}

}



// prepend()
// Insert new element into L. If List is non-empty, insertion takes place
// before front element.
void prepend(List L, ListElement data){
	
	Node* nnode =  newNode(data);

	nnode->data = data;

	if(length(L) == 0){

		L->front = nnode;
		L->back = nnode; 
	
	} else {

		nnode->next = L->front;
		L->front->prev = nnode;
		L->front = nnode;

		if(L->cursorIndex != -1){
			L->cursorIndex++;

		}	

	}

	L->length = L->length+1;
}

// append()
// Insert new element into L. If List is non-empty, insertion takes place
// after back element.
void append(List L, ListElement data){

	Node* nnode = newNode(data);
	
	if(length(L) == 0){

		L->front = nnode;
		L->back = nnode;
	
	} else {
	
	nnode->prev = L->back;
        L->back->next = nnode;
        L->back = nnode;

	}

	L->length++;

}



// insertBefore()
// Insert new element before cursor. Pre: length()>0, position()>=0
void insertBefore(List L, ListElement data){
	if (length(L) <= 0 || L->cursorIndex < 0) {

		fprintf(stderr, "List Error: insertBefore() preconditions not met\n");
		exit(EXIT_FAILURE);

	}

	if(L->cursor == L->front){

		prepend(L, data);
		return;

	}

	Node* nnode = newNode(data);
	nnode->next = L->cursor;
	nnode->prev = L->cursor->prev;
	L->cursor->prev->next = nnode;
	L->cursor->prev = nnode;
	L->length++;
	L->cursorIndex++;

}

// insertAfter()
// Inserts new element after cursor. Pre: length()>0, position()>=0

void insertAfter(List L, ListElement x) {

	if (length(L) <= 0 || L->cursorIndex < 0) {

		fprintf(stderr, "List Error: insertAfter() preconditions not met\n");
		exit(EXIT_FAILURE);

	}

	if(L->cursor == L->back){

		append(L,x);
		return;

	}

	Node* n = newNode(x);
	n->prev = L->cursor;
	n->next = L->cursor->next;
	L->cursor->next->prev = n;
	L->cursor->next = n;
	L->length++;

}

// deleteFront()
// Deletes the front element. Pre: length()>0
void deleteFront(List L){

	if (length(L) <= 0) {

		fprintf(stderr, "List Error: deleteFront() on empty list\n");
		exit(EXIT_FAILURE);	

	}
	

	Node *old = L->front;
	Node* next = old->next;


	if (L->cursor == old){

		L->cursor = NULL;
		L->cursorIndex = -1;
		
	} else if (L->cursorIndex != -1) {

		L->cursorIndex--;

	}



	L->front = next;

	if(next != NULL){

		next->prev =  NULL;

	} else {

		L->back = NULL;

	}

	if (L->cursor == old){

		L->cursor = NULL;
		L->cursorIndex = -1;
	}
	
	free(old);
	L->length--;
}


// deleteBack()
// Deletes the back element. Pre: length()>0
void deleteBack(List L){


    	if (L == NULL) {

		fprintf(stderr, "List Error: deleteBack() called on NULL List reference\n");
		exit(EXIT_FAILURE);

	}
    	if (length(L) == 0) {
	
	    	return;

    	}


    	Node *old  = L->back;       
    	Node *prev = old->prev;     

    	L->back = prev;
    	if (prev != NULL) {

		prev->next = NULL;

	} else {

		L->front = NULL;

	}


   	 if (L->cursor == old){

		L->cursor = NULL;
		L->cursorIndex = -1; 

    	}

    	free(old);
   	L->length--;
}

// delete()
// Deletes cursor element, making cursor undefined. Pre: length()>0, position()>=0
void delete(List L){

	if (length(L) <= 0 || L->cursorIndex < 0){

		fprintf(stderr, "List Error: delete() preconditions not met\n");
		exit(EXIT_FAILURE);

	}
	
	Node* TBD = L->cursor;

	if(TBD->prev != NULL){
	
		TBD->prev->next = TBD->next;

	} else {

		L->front = TBD->next;

	}


	if(TBD->next != NULL){

		TBD->next->prev = TBD->prev;

	} else {

		L->back = TBD->prev;

	}


	free(TBD);
	L->cursor = NULL;
	L->cursorIndex = -1;
	L->length = L->length - 1;
}




// other operations


// printList()
// Prints a string representation of L consisting of a comma separated sequence
// of integers, surrounded by parentheses, with front on left, to the stream
// pointed to by out.
void printList(FILE* out, List L){

	for(Node* cur = L->front; cur; cur = cur->next){

		fprintf(out, "%d", cur->data);
		
		if(cur->next){

			fputc(' ', out);

		}

	}

}



// copyList()
// Returns a new List representing the same integer sequence as L. The cursor
// in the new list is undefined, regardless of the state of the cursor in L. The
// List L is unchanged.
List copyList(List L){

	if(L == NULL) {

		fprintf(stderr, "List Error: copyList() called on NULL List reference\n");
		exit(EXIT_FAILURE);

	}


	List new = newList();

	for( Node* cur = L->front; cur != NULL; cur = cur->next) {

		append(new, cur->data);

	}
	
	return new;	

}
// join()
// Returns the concatenation of A followed by B. The cursor in the new List is
// undefined, regardless of the states of the cursors A in and B. The states of
// A and B are unchanged.
List join(List A, List B){

	if( A == NULL || B == NULL){

		fprintf(stderr, "List: Error: join() called on Null list\n");
		exit(EXIT_FAILURE);

	}

	List new = newList();

	for(Node* cur = A->front; cur != NULL; cur = cur->next){

		append(new, cur->data);

	}


	for(Node* cur = B->front; cur != NULL; cur = cur->next){

		append(new, cur->data);

	}

	return new;

}





// split()
// Removes all elements before (in front of but not equal to) the cursor element
// in L. The cursor element in L is unchanged. Returns a new List consisting of
// all the removed elements. The cursor in the returned list is undefined.
// Pre: length(L)>0, position(L)>=0
List split(List L){

	if(length(L) <= 0 || L->cursorIndex < 0){

		fprintf(stderr, "List Error: split() preconditions not met\n");
		exit(EXIT_FAILURE);

	}

	
	if(L->cursorIndex == 0){

		return newList();

	}

	List new = newList();

	
	for(Node* cur = L->front; cur != NULL && cur != L->cursor; cur = cur->next){

		append(new, cur->data);

	}

	Node* cur1 = L->front;
	
	while(cur1 != NULL && cur1 != L->cursor){

		Node* nxt = cur1->next;
		free(cur1);
		cur1 = nxt;
	
	}

	L->front = L->cursor;
	L->front->prev = NULL;
	L->length -= new->length;
	L->cursorIndex = 0;
	

	return new;
}
