#include "patching/Patches.h"
#include "data/SignatureData.h"

#include <iostream>
#include <stdexcept>

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "Usage: usaBaseProfileTests <USA base fixture directory>\n";
        return 2;
    }

    try {
        const auto fixture = std::filesystem::path(argv[1]);
        const auto code = Mc3ds::ReadFile(fixture / "code.bin");
        const auto header = Mc3ds::ReadFile(fixture / "exheader.bin");
        const auto icon = Mc3ds::ReadFile(fixture / "USA_base_icon.bin");

        if (Mc3ds::Sha256(icon) != "0365a29ab9780eda57903c63576890d933540b01c5d9274c28f97a5462426f02") {
            throw std::runtime_error("USA base icon fixture hash mismatch");
        }

        const auto result = Mc3ds::PatchGame(code, header, icon, false, Mc3ds::EControlMode::L_CIRCLE_PAD, false);
        const auto ips = Mc3ds::CreateIpsPatch(code, result.code, result.ipsOverwriteRanges);
        if (Mc3ds::ApplyIpsPatch(code, ips) != result.code) {
            throw std::runtime_error("USA base IPS round trip did not reproduce the patched executable");
        }
        if (result.code == code || result.exheader == header || result.icon == icon) {
            throw std::runtime_error("USA base patch did not update all expected output sections");
        }

        auto rejected = false;
        try {
            static_cast<void>(Mc3ds::PatchGame(result.code, header, icon, true));
        } catch (const std::exception &) {
            rejected = true;
        }
        if (!rejected) {
            throw std::runtime_error("Already-patched USA base executable was accepted");
        }

        auto changed = code;
        const auto &spec = Mc3ds::patchSpecs.front();
        const auto signature = Mc3ds::TSignature{spec.name, Mc3ds::FromHex(spec.signatureHex),
            Mc3ds::FromHex(spec.maskHex), spec.targetOffset};
        const auto offset = Mc3ds::FindUnique(code, signature);
        changed.at(offset) ^= 0xff;
        rejected = false;
        try {
            static_cast<void>(Mc3ds::PatchGame(changed, header, icon, true));
        } catch (const std::exception &) {
            rejected = true;
        }
        if (!rejected) {
            throw std::runtime_error("Modified USA base signature passed the guarded profile");
        }

        std::cout << "USA base complete patch function and IPS round trip passed\n"
                  << "Input SHA-256: " << Mc3ds::Sha256(code) << "\n"
                  << "Patched SHA-256: " << Mc3ds::Sha256(result.code) << "\n"
                  << "IPS bytes: " << ips.size() << "\n";
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}
