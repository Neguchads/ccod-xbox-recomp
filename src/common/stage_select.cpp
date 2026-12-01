#include "stage_select.h"
#include "dev_runtime.h"

namespace dev::stage_select {

// Variável compartilhada entre dev_menu.cpp (envia) e hooks.cpp (consome).
// Definida aqui (não inline no header) para garantir uma única instância
// em todo o programa, evitando que cada unidade de tradução tenha sua própria cópia.
std::atomic<uint64_t> request{0};
enum class Status { Idle, Queued, Rejected, Submitted };
std::atomic<Status> status{Status::Idle};

uint32_t NowMs() {
    return uint32_t(std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count());
}

}  // namespace dev::stage_select
