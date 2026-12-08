#include <iostream>
#include <string>

#include "MPokemon_i.c"

using namespace std;

const string CARD_NAMES[MPokemon__CARDS__max] = {
    "Charmander", "Charmeleon", "Charizard",
    "Squirtle", "Wartortle", "Blastoise",
    "Bulbasaur", "Ivysaur", "Venusaur",
    "Pikachu", "Raichu", "Snorlax",
    "Eevee", "Vaporeon", "Flareon", "Jolteon",
    "Energia Fogo", "Energia Agua", "Energia Planta",
    "Energia Eletrica", "Energia Incolor",
    "Pocao", "Pesquisa do Professor"
};

string cardName(MPokemon__CARDS c) {
    if (c >= 0 && c < MPokemon__CARDS__max) return CARD_NAMES[c];
    return "Desconhecida";
}

void mostrarEstadoReal() {
    cout << "\n=== ESTADO REAL ===\n";
    cout << "Turno: P" << (MPokemon__current_turn == MPokemon__P1 ? "1" : "2")
         << " | Pontos -> P1: " << MPokemon__points[MPokemon__P1]
         << " | P2: " << MPokemon__points[MPokemon__P2] << "\n";

    cout << "Ativo P1: " << (MPokemon__has_pokemon[MPokemon__ACTIVE_P1]
            ? cardName(MPokemon__field_pokemon[MPokemon__ACTIVE_P1]) +
              " (HP: " + to_string(MPokemon__field_health[MPokemon__ACTIVE_P1]) +
              ", Energias: " + to_string(MPokemon__energy_count[MPokemon__ACTIVE_P1]) + ")"
            : "Vazio") << "\n";

    cout << "Ativo P2: " << (MPokemon__has_pokemon[MPokemon__ACTIVE_P2]
            ? cardName(MPokemon__field_pokemon[MPokemon__ACTIVE_P2]) +
              " (HP: " + to_string(MPokemon__field_health[MPokemon__ACTIVE_P2]) +
              ", Energias: " + to_string(MPokemon__energy_count[MPokemon__ACTIVE_P2]) + ")"
            : "Vazio") << "\n";

    MPokemon__PLAYERS cur = MPokemon__current_turn;
    cout << "Mao P" << (cur == MPokemon__P1 ? "1" : "2") << ": ";
    for (int i = 1; i <= MPokemon__player_hand_len[cur]; ++i) {
        cout << "[" << i << ": " << cardName(MPokemon__player_hand_arr[cur][i]) << "] ";
    }
    cout << "\n===================\n";
}

int main() {
    MPokemon__INITIALISATION();

    int d1, d2;
    cout << "Deck P1 (1-4): ";
    cin >> d1;
    MPokemon__set_deck(MPokemon__P1, d1);

    cout << "Deck P2 (1-4): ";
    cin >> d2;
    MPokemon__set_deck(MPokemon__P2, d2);

    MPokemon__shuffle_decks();

    int c1, c2;
    cout << "\nMao P1: ";
    for (int i = 1; i <= MPokemon__player_hand_len[MPokemon__P1]; ++i)
        cout << "[" << i << ": " << cardName(MPokemon__player_hand_arr[MPokemon__P1][i]) << "] ";
    cout << "\nIndice mao P1 (1-5) para Ativo: ";
    cin >> c1;
    MPokemon__place_active(MPokemon__P1, c1);

    cout << "\nMao P2: ";
    for (int i = 1; i <= MPokemon__player_hand_len[MPokemon__P2]; ++i)
        cout << "[" << i << ": " << cardName(MPokemon__player_hand_arr[MPokemon__P2][i]) << "] ";
    cout << "\nIndice mao P2 (1-5) para Ativo: ";
    cin >> c2;
    MPokemon__place_active(MPokemon__P2, c2);

    MPokemon__finish_setup();

    int op = -1;
    while (!MPokemon__game_ended && op != 0) {
        mostrarEstadoReal();
        cout << "1-play_card | 2-attack | 3-retreat | 4-replace_active | 5-end_turn | 6-victory | 0-sair: ";
        cin >> op;

        if (op == 1) {
            int idx, slot;
            cout << "Indice mao (1.." << MPokemon__player_hand_len[MPokemon__current_turn] << ") e Slot (0..7): ";
            cin >> idx >> slot;
            MPokemon__play_card(idx, static_cast<MPokemon__FIELD>(slot));
        } else if (op == 2) {
            MPokemon__attack();
        } else if (op == 3) {
            int slot;
            cout << "Slot banco (1..3 ou 5..7): ";
            cin >> slot;
            MPokemon__retreat(static_cast<MPokemon__FIELD>(slot));
        } else if (op == 4) {
            int slot;
            cout << "Slot banco (1..3 ou 5..7): ";
            cin >> slot;
            MPokemon__replace_active(static_cast<MPokemon__FIELD>(slot));
        } else if (op == 5) {
            MPokemon__end_turn();
        } else if (op == 6) {
            int p;
            MPokemon__PLAYERS vencedor;
            cout << "Jogador (0=P1, 1=P2): ";
            cin >> p;
            MPokemon__victory(static_cast<MPokemon__PLAYERS>(p), &vencedor);
        }
    }

    mostrarEstadoReal();
    return 0;
}