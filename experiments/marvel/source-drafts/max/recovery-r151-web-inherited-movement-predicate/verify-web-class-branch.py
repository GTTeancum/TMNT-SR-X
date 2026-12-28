#!/usr/bin/env python3
"""Host unit check of the exact patched class-routing fragment only.
Neither an actual Player instance nor any controller input is created."""
import pathlib
import re
import subprocess
import sys
import tempfile

source = pathlib.Path(sys.argv[1]).read_text()
header = pathlib.Path(sys.argv[2]).read_text()
enum = re.search(r"typedef enum MarvelStage01BodyClass \{.*?\} MarvelStage01BodyClass;", header, re.S)
assert enum
marker = "/* Game.exe #9634 virtual #9635:"
i = source.index(marker)
begin = source.rfind("        if(b->has_web){", 0, i)
end = source.index("\n        }", i) + len("\n        }")
assert begin >= 0
fragment = source[begin:end]
assert source.count(fragment) == 1
test = r'''#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
''' + enum.group(0) + r'''
typedef struct FixtureInput { MarvelStage01BodyClass type; } FixtureInput;
typedef struct FixtureLease { const FixtureInput *input; } FixtureLease;
typedef struct FixturePlan { const FixtureLease *lease; } FixturePlan;
typedef struct FixtureRoute { bool has_web; const FixturePlan *plan; } FixtureRoute;
static bool use_base_route(MarvelStage01BodyClass t, bool has_web) {
    const FixtureInput input={t};
    const FixtureLease lease={&input};
    const FixturePlan plan={&lease};
    const FixtureRoute route={has_web,&plan},*b=&route;
    do {
''' + fragment + r'''
        return true;
    } while(0);
    return false;
}
int main(void) {
    unsigned n=0;
    for(int v=0;v<MARVEL_BODY_TEMPLATE_CLASS_COUNT;v++) {
        const MarvelStage01BodyClass t=(MarvelStage01BodyClass)v;
        assert(use_base_route(t,false)); ++n;
        const bool inherited=t==MARVEL_BODY_TEMPLATE_SPIDERMAN||t==MARVEL_BODY_TEMPLATE_VENOM;
        assert(use_base_route(t,true)==inherited); ++n;
    }
    printf("PASS: %u class-route fixture checks; no product actor or input\n",n);
}
'''
with tempfile.TemporaryDirectory() as d:
    path = pathlib.Path(d)
    (path / "test.c").write_text(test)
    subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror","-fsanitize=undefined",
                    "-o",str(path/"test"),str(path/"test.c")],check=True)
    subprocess.run([str(path/"test")],check=True)
