#pragma once

#include <cstdint>

namespace dev {
// IDs in the Xbox text table. Keep [size] and [port] for the native formatter.
inline constexpr const char* PcSaveText(uint32_t id, bool portuguese) {
    switch (id) {
    case 1542: return portuguese ? "Escolha um espaço para salvar o jogo concluído." : "Choose a slot to save game clear data.";
    case 1547: return portuguese ? "Escolha um espaço para salvar o modo Crazy." : "Choose a slot to save Crazy mode data.";
    case 1553: return portuguese ? "Escolha um jogo salvo para carregar." : "Choose a save to load.";
    case 1555: return portuguese ? "Espaço 1" : "Save slot 1";
    case 1557: return portuguese ? "Espaço 2" : "Save slot 2";
    case 1559: case 1627: return portuguese ? "Libere [size] KB no computador para salvar." : "Free up [size] KB on your PC to save.";
    case 1560: return portuguese ? "O arquivo está corrompido. Não é possível salvar ou carregar." : "Save data is corrupted. Saving and loading are unavailable.";
    case 1561: return portuguese ? "Escolha um espaço para o novo jogo salvo." : "Choose a slot for the new save.";
    case 1568: return portuguese ? "Escolha um espaço para salvar." : "Choose a slot to save to.";
    case 1570: return portuguese ? "Mantenha o jogo aberto." : "Keep the game open.";
    case 1571: return portuguese ? "O local dos jogos salvos está indisponível." : "Save storage is unavailable.";
    case 1572: case 1628: case 1633: case 1634: return portuguese ? "O espaço [port] está indisponível." : "Save slot [port] is unavailable.";
    case 1573: return portuguese ? "Verificando jogos salvos..." : "Checking save files...";
    case 1574: return portuguese ? "Criar um jogo salvo no espaço [port]?" : "Create a new save in slot [port]?";
    case 1576: return portuguese ? "O local dos jogos salvos precisa ser preparado. Preparar agora?" : "Save storage is uninitialized. Set it up?";
    case 1577: return portuguese ? "Carregar este jogo salvo?" : "Load this save?";
    case 1578: return portuguese ? "Sobrescrever este jogo salvo?" : "Overwrite this save?";
    case 1579: return portuguese ? "Salvar o jogo?" : "Save the game?";
    case 1580: return portuguese ? "O local dos jogos salvos mudou. Criar um jogo salvo mesmo assim?" : "Save storage changed. Create a new save anyway?";
    case 1581: return portuguese ? "O local dos jogos salvos mudou. Salvar mesmo assim?" : "Save storage changed. Save anyway?";
    case 1582: return portuguese ? "Verificação cancelada. Iniciar o jogo?" : "Check canceled. Start the game?";
    case 1583: return portuguese ? "Cancelar a criação do jogo salvo?" : "Cancel creating the save?";
    case 1584: return portuguese ? "Cancelar o carregamento?" : "Cancel loading?";
    case 1585: return portuguese ? "Cancelar a gravação?" : "Cancel saving?";
    case 1586: return portuguese ? "O arquivo está corrompido. Iniciar mesmo assim?" : "Save data is corrupted. Start anyway?";
    case 1591: return portuguese ? "Preparação cancelada. Cancelar a gravação?" : "Setup canceled. Cancel saving?";
    case 1592: return portuguese ? "Preparação cancelada. Cancelar a criação do jogo salvo?" : "Setup canceled. Cancel creating the save?";
    case 1594: case 1602: return portuguese ? "São necessários [size] KB no computador. Iniciar mesmo assim?" : "Saving requires [size] KB on your PC. Start anyway?";
    case 1595: return portuguese ? "São necessários [size] KB. Cancelar a criação do jogo salvo?" : "Saving requires [size] KB. Cancel creating the save?";
    case 1596: return portuguese ? "São necessários [size] KB. Cancelar o carregamento?" : "Saving requires [size] KB. Cancel loading?";
    case 1597: return portuguese ? "São necessários [size] KB. Cancelar a gravação?" : "Saving requires [size] KB. Cancel saving?";
    case 1598: return portuguese ? "Espaço [port] indisponível. Gravar exige [size] KB. Iniciar mesmo assim?" : "Slot [port] is unavailable. Saving requires [size] KB. Start anyway?";
    case 1599: return portuguese ? "Espaço [port] indisponível. Cancelar a criação do jogo salvo?" : "Slot [port] is unavailable. Cancel creating the save?";
    case 1600: return portuguese ? "Espaço [port] indisponível. Cancelar o carregamento?" : "Slot [port] is unavailable. Cancel loading?";
    case 1601: return portuguese ? "Espaço [port] indisponível. Cancelar a gravação?" : "Slot [port] is unavailable. Cancel saving?";
    case 1603: return portuguese ? "O local precisa ser preparado. Cancelar a criação do jogo salvo?" : "Storage needs setup. Cancel creating the save?";
    case 1604: return portuguese ? "O local precisa ser preparado. Cancelar o carregamento?" : "Storage needs setup. Cancel loading?";
    case 1605: return portuguese ? "O local precisa ser preparado. Cancelar a gravação?" : "Storage needs setup. Cancel saving?";
    case 1606: return portuguese ? "Criando jogo salvo..." : "Creating a save...";
    case 1607: return portuguese ? "Excluindo jogo salvo..." : "Deleting the save...";
    case 1609: return portuguese ? "Falha ao carregar do espaço [port]." : "Could not load from slot [port].";
    case 1610: return portuguese ? "O local dos jogos salvos está indisponível. Verificar de novo?" : "Save storage is unavailable. Check again?";
    case 1617: case 1618: return portuguese ? "Jogo carregado." : "Game loaded.";
    case 1619: return portuguese ? "Jogo carregado do espaço [port]." : "Game loaded from slot [port].";
    case 1620: return portuguese ? "Jogo salvo." : "Game saved.";
    case 1621: return portuguese ? "Preparando espaço [port]..." : "Preparing slot [port]...";
    case 1622: case 1623: return portuguese ? "Carregando..." : "Loading...";
    case 1624: return portuguese ? "Verificação cancelada." : "Check canceled.";
    case 1626: return portuguese ? "O arquivo do espaço [port] está corrompido." : "Save in slot [port] is corrupted.";
    case 1629: return portuguese ? "O local dos jogos salvos precisa ser preparado." : "Save storage needs setup.";
    case 1630: case 1640: return portuguese ? "O espaço [port] precisa ser preparado." : "Slot [port] needs setup.";
    case 1631: return portuguese ? "O espaço [port] está vazio." : "Slot [port] is empty.";
    case 1632: return portuguese ? "Espaço insuficiente para gravar no espaço [port]." : "Not enough space for slot [port].";
    case 1635: return portuguese ? "Salvando no computador..." : "Saving to your PC...";
    default: return nullptr;
    }
}
}
