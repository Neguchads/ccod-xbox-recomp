#include "../src/common/dev_runtime.h"
#include <cassert>
#include <cstdio>
using namespace dev;

int main() {
    // Slots inicialmente invalidos (sem jogo carregado)
    for (uint32_t i = 0; i < kQuickSaveSlots; ++i)
        assert(!QuickSaveExists(i));

    auto list = QuickSaveList();
    assert(list.empty());

    // Salvar sem jogo carregado falha
    assert(!QuickSave(0, "sem-jogo"));

    // Delete de slot inexistente falha
    assert(!QuickSaveDelete(0));
    assert(!QuickSaveDelete(kQuickSaveSlots - 1));

    // Load de slot inexistente falha
    assert(!QuickLoad(0));

    printf("QuickSave: structure OK (no game loaded, saves disabled)\n");
    return 0;
}
