// savekit-profile: saves and loads one big game 1000 times, and times each step with Tracekit.
// Writes savekit-trace.json. Open it at https://ui.perfetto.dev

#include <cstdint>
#include <iostream>
#include <vector>

#include <tracekit/tracekit.hpp>

#include "savekit/file_format.hpp"
#include "savekit/game_record.hpp"

int main() {
    // The sample files are too small to time, so make one big game.
    savekit::GameRecord game;
    game.white = "white";
    game.black = "black";
    game.moves.assign(5000, 1);
    game.move_times.assign(5000, 2);

    for (int run = 0; run < 1000; run++) {
        // SAVE
        std::vector<std::uint8_t> payload;
        {
            TRACEKIT_SCOPE("save_game");
            payload = savekit::save_game(game);
        }
        std::vector<std::uint8_t> file;
        {
            TRACEKIT_SCOPE("wrap_payload");
            file = savekit::wrap_payload(payload);
        }
        {
            TRACEKIT_SCOPE("write_file");
            savekit::write_file("profile.bin", file);
        }

        // LOAD
        std::vector<std::uint8_t> bytes;
        {
            TRACEKIT_SCOPE("read_file");
            bytes = savekit::read_file("profile.bin");
        }
        savekit::ParsedFile parsed;
        {
            TRACEKIT_SCOPE("parse_file");
            parsed = savekit::parse_file(bytes);
        }
        savekit::GameRecord loaded;
        {
            TRACEKIT_SCOPE("load_game");
            loaded = savekit::load_game(parsed.payload);
        }

        // Make sure the game came back the same.
        if (loaded != game) {
            std::cerr << "error: the game came back different\n";
            return 1;
        }
    }

    tracekit::save_trace("savekit-trace.json");
    std::cout << "done, open savekit-trace.json in Perfetto\n";
    return 0;
}
