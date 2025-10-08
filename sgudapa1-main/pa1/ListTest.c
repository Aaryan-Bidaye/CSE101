#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "List.h"

static void ok(int cond, const char* name) {
	fprintf(stdout, "%s: %s\n", cond ? "SUCCESS" : "FAIL", name);
}
static List fromArray(const int* a, int n) {
    	List L = newList();
    	for (int i = 0; i < n; i++) {
	
		append(L, a[i]);
	
	}
    	
	return L;
}
static int listEqualsArray(List L, const int* a, int n) {
    	List E = fromArray(a, n);
   	int same = equals(L, E);
    	freeList(&E);
    	return same;
	
}

static void test_new_free(void) {
    	List L = newList();
    	ok(L != NULL, "newList() returns non-NULL");
    	ok(length(L) == 0, "new list has length 0");
    	ok(position(L) == -1, "new list has undefined cursor (position -1)");
    	freeList(&L);
    	ok(L == NULL, "freeList(&L) sets L to NULL");
}

static void test_length_position(void) {
    	List L = newList();
    	int x[] = {1,2,3};
   
       	for (int i=0;i<3;i++) append(L, x[i]);

		ok(length(L) == 3, "length after three appends is 3");
    		ok(position(L) == -1, "position is -1 when cursor undefined");
   	 	moveFront(L);
    		ok(position(L) == 0, "position is 0 at front");
    		moveBack(L);
    		ok(position(L) == 2, "position is last index at back");
    		freeList(&L);

}

static void test_front_back_get(void) {
    	List L = newList();
    	int x[] = {10,20,30};
    	for (int i=0;i<3;i++) append(L, x[i]);
    	
		ok(front(L) == 10, "front() returns first element");
    		ok(back(L) == 30,  "back() returns last element");
    		moveFront(L);
    		ok(get(L) == 10,   "get() at front");
    		moveBack(L);
    		ok(get(L) == 30,   "get() at back");
    		freeList(&L);
}

static void test_clear(void) {
    	List L = newList();
    	int x[] = {7,8,9};
    
	for (int i=0;i<3;i++) append(L, x[i]);
    		moveFront(L); 
    		clear(L);
    		ok(length(L) == 0, "clear() => length 0");
    		ok(position(L) == -1, "clear() => cursor undefined");
    		append(L, 1);
    		ok(length(L) == 1, "can reuse list after clear()");
    		freeList(&L);
}

static void test_set(void) {
    	List L = fromArray((int[]){1,2,3}, 3);
    	moveFront(L);            
    	set(L, 99);
    	ok(listEqualsArray(L, (int[]){99,2,3}, 3), "set() overwrites cursor element");
    	freeList(&L);
}

static void test_moveFront_moveBack_movePrev_moveNext(void) {
    	List L = fromArray((int[]){4,5,6}, 3);
    	moveFront(L);                     
    	ok(position(L) == 0, "moveFront -> pos 0");
    	moveNext(L);                     
    	ok(position(L) == 1, "moveNext -> pos 1");
    	movePrev(L);                      
    	ok(position(L) == 0, "movePrev -> pos 0");
    	moveBack(L);                      
    	ok(position(L) == 2, "moveBack -> last index");
    	moveNext(L);                      
    	ok(position(L) == -1, "moveNext at back -> undefined");
    	freeList(&L);
}

static void test_prepend_append(void) {
    	List L = newList();
    	append(L, 2); append(L, 3); 
    	prepend(L, 1);              
    	ok(listEqualsArray(L, (int[]){1,2,3}, 3), "prepend/append build correct order");
    
    	moveFront(L);               
    	prepend(L, 0);              
    	ok(position(L) == 1, "prepend shifts cursorIndex when defined");
    	freeList(&L);
}

static void test_insertBefore_insertAfter(void) {
    	List L = fromArray((int[]){1,3,5}, 3);
    	moveFront(L);              
    	insertAfter(L, 2);         
    	moveNext(L);                
    	insertBefore(L, 99);        
    	ok(listEqualsArray(L, (int[]){1,99,2,3,5}, 5), "insertBefore/insertAfter around cursor");
    	freeList(&L);
}

static void test_deleteFront_deleteBack_delete(void) {
    	List L = fromArray((int[]){10,20,30,40}, 4);
    	deleteFront(L);                            
    	deleteBack(L);                             
    	moveFront(L); moveNext(L);                 
    	delete(L);                                
    	ok(listEqualsArray(L, (int[]){20}, 1), "deleteFront/deleteBack/delete leave expected sequence");
    	ok(position(L) == -1, "delete() makes cursor undefined");
    	freeList(&L);
}

static void test_equals(void) {
    	List A = fromArray((int[]){1,2,3}, 3);
    	List B = fromArray((int[]){1,2,3}, 3);
    	List C = fromArray((int[]){1,2,4}, 3);
    	ok(equals(A,B), "equals(A,B) true for same content");
    	ok(!equals(A,C), "equals(A,C) false for different content");
    	append(B, 9);
    	ok(!equals(A,B), "equals false when lengths differ");
    	freeList(&A); freeList(&B); freeList(&C);
}

static void test_copyList(void) {
    	List A = fromArray((int[]){5,6,7}, 3);
    	List C = copyList(A);
    	ok(equals(A, C), "copyList(A) has same content");
   
    	append(C, 42);
    	ok(!equals(A, C), "A unchanged after modifying copy");
    	freeList(&A); freeList(&C);
}

static void test_join(void) {
    	List A = fromArray((int[]){1,2}, 2);
   	List B = fromArray((int[]){3,4,5}, 3);
    	List D = join(A,B);
    	ok(listEqualsArray(D, (int[]){1,2,3,4,5}, 5), "join(A,B) concatenates");
    
    	ok(listEqualsArray(A, (int[]){1,2}, 2), "join does not change A");
    	ok(listEqualsArray(B, (int[]){3,4,5}, 3), "join does not change B");
    	freeList(&A); freeList(&B); freeList(&D);
}

static void test_split(void) {
    
    	List L = fromArray((int[]){11,22,33,44,55}, 5);
    	moveFront(L); moveNext(L); moveNext(L); moveNext(L); 
    	List P = split(L);   

    	ok(listEqualsArray(P, (int[]){11,22,33}, 3), "split returns prefix before cursor");
    	ok(listEqualsArray(L, (int[]){44,55}, 2), "split leaves suffix starting at cursor in L");
    	ok(position(L) == 0, "split keeps cursor at index 0 in L");

    
    	clear(L);
    	int x[] = {7,8,9};
    	for(int i=0;i<3;i++) {
		
		append(L, x[i]); 

	}
       		moveFront(L);                          
    		List Q = split(L);                     
    		ok(length(Q) == 0, "split at front returns empty list");
    		ok(listEqualsArray(L, (int[]){7,8,9}, 3), "split at front leaves L unchanged");

    		freeList(&P);
	       	freeList(&Q); 
		freeList(&L);
}

static void test_printList(void) {
    
    	List L = fromArray((int[]){1,2,3}, 3);	
    	printList(stdout, L); fputc('\n', stdout);
    	ok(1, "printList(stdout, L) executed");
    	freeList(&L);

}

int main(void) {
    	fprintf(stdout, "\n=== List ADT Unit Tests ===\n\n");

    	test_new_free();
    	test_length_position();
    	test_front_back_get();
    	test_clear();
    	test_set();
    	test_moveFront_moveBack_movePrev_moveNext();
    	test_prepend_append();
    	test_insertBefore_insertAfter();
    	test_deleteFront_deleteBack_delete();
    	test_equals();
    	test_copyList();
    	test_join();
    	test_split();
    	test_printList();

   	fprintf(stdout, "\nAll tests finished.\n");
    	return EXIT_SUCCESS;
}
