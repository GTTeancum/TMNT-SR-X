#include "marvel_logo_ctor_shell_scope.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 assert(marvel_logo_ctor_shell_scope(true,true,false,false,true,19,true,true,0));
 assert(!marvel_logo_ctor_shell_scope(false,true,false,false,true,19,true,true,0));
 assert(!marvel_logo_ctor_shell_scope(true,false,false,false,true,19,true,true,0));
 assert(!marvel_logo_ctor_shell_scope(true,true,true,false,true,19,true,true,0));
 assert(!marvel_logo_ctor_shell_scope(true,true,false,true,true,19,true,true,0));
 assert(!marvel_logo_ctor_shell_scope(true,true,false,false,false,19,true,true,0));
 assert(!marvel_logo_ctor_shell_scope(true,true,false,false,true,0,true,true,0));
 assert(!marvel_logo_ctor_shell_scope(true,true,false,false,true,19,false,true,0));
 assert(!marvel_logo_ctor_shell_scope(true,true,false,false,true,19,true,false,0));
 assert(!marvel_logo_ctor_shell_scope(true,true,false,false,true,19,true,true,1));
 puts("PASS ctor shell scalar 1+9-; no actual source ctor execution");return 0;
}
