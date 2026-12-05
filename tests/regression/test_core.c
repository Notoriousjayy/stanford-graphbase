#include "gb_graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"failed: %s at %d\n",#c,__LINE__); return EXIT_FAILURE; } } while (0)
int main(void)
{
    Graph *g = gb_new_graph(2), *other;
    Arc *a;
    long i, count = 0;
    CHECK(g);
    for (i=0;i<101;i++) gb_new_arc(g->vertices,g->vertices+1,i);
    gb_new_edge(g->vertices,g->vertices+1,42);
    CHECK(g->m==103);
    CHECK(g->vertices->arcs->tip == g->vertices+1);
    CHECK((g->vertices->arcs+1)->tip == g->vertices);
    gb_new_edge(g->vertices,g->vertices,7);
    CHECK(g->m==105);
    for(a=g->vertices->arcs;a;a=a->next) { CHECK(count<105); ++count; }
    for(a=g->vertices[1].arcs;a;a=a->next) { CHECK(count<105); ++count; }
    CHECK(count==105);
    g->vertices->name=gb_save_string("first");
    g->ww.I=1234;
    other=gb_new_graph(1);
    CHECK(other);
    other->vertices->name=gb_save_string("other");
    switch_to_graph(g);
    CHECK(g->ww.I==1234);
    CHECK(strcmp(g->vertices->name,"first")==0);
    gb_new_arc(g->vertices,g->vertices+1,11);
    CHECK(g->m==106 && other->m==0);
    strcpy(g->id,"a"); strcpy(other->id,"b");
    make_compound_id(g,"copy(",g,")");
    CHECK(strcmp(g->id,"copy(a)")==0);
    make_double_compound_id(g,"union(",g,",",other,")");
    CHECK(strcmp(g->id,"union(copy(a),b)")==0);
    {
        char large[500];
        memset(large,'x',sizeof large-1); large[sizeof large-1]='\0';
        make_compound_id(g,large,other,")");
        CHECK(strlen(g->id)==ID_FIELD_SIZE-1);
        make_double_compound_id(g,"union(",g,large,other,")");
        CHECK(strlen(g->id)<=ID_FIELD_SIZE-1);
    }
    gb_recycle(other);
    gb_recycle(g);
    CHECK(gb_new_graph(-1)==NULL);
    g=gb_new_graph(1);
    CHECK(g);
    gb_recycle(g);
    puts("core regression checks passed");
    return EXIT_SUCCESS;
}
