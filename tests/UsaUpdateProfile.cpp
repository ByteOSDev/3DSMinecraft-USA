#include "patching/Patches.h"

#include <iostream>
#include <stdexcept>

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "Usage: usaUpdateProfileTests <USA update fixture directory>\n";
        return 2;
    }
    try {
        const auto fixture = std::filesystem::path(argv[1]);
        const auto code = Mc3ds::ReadFile(fixture / "code.bin");
        const auto header = Mc3ds::ReadFile(fixture / "exheader.bin");
        const auto icon = Mc3ds::ReadFile(fixture / "USA_update_icon.bin");
        if (code.size() != 9674752) {
            throw std::runtime_error("USA update executable fixture size mismatch");
        }
        if (Mc3ds::Sha256(code) != Mc3ds::usaUpdateOriginalCodeHash) {
            throw std::runtime_error("USA update executable fingerprint mismatch");
        }
        if (Mc3ds::Sha256(icon) != "ff156583a012c962475909b01dadec5c356afa634a36f4c80a19bc4817b15972") {
            throw std::runtime_error("USA update icon fixture hash mismatch");
        }
        const auto result = Mc3ds::PatchGame(code, header, icon, false,
            Mc3ds::EControlMode::L_CIRCLE_PAD, false);
        if (result.knownExecutable) {
            throw std::runtime_error("Experimental USA candidate was incorrectly marked as a released profile");
        }
        const auto ips = Mc3ds::CreateIpsPatch(code, result.code, result.ipsOverwriteRanges);
        if (Mc3ds::Sha256(result.code) != "cd7186530cc1f392f44d86b4cb0b9da52b9991904ac9fd64aec542d0d23246e0") {
            throw std::runtime_error("USA update patched output fingerprint changed");
        }
        if (Mc3ds::ApplyIpsPatch(code, ips) != result.code) {
            throw std::runtime_error("USA update IPS round trip failed");
        }
        if (result.code == code || result.exheader == header || result.icon == icon) {
            throw std::runtime_error("USA update candidate did not change all expected output sections");
        }
        auto changed = code;
        changed.at(0xd5990) ^= 1;
        bool rejected = false;
        try {
            static_cast<void>(Mc3ds::PatchGame(changed, header, icon, true));
        } catch (const std::exception &) {
            rejected = true;
        }
        if (!rejected) {
            throw std::runtime_error("Modified USA update ABI guard was accepted");
        }
        std::cout << "USA update candidate structural and IPS checks passed\n"
                  << "Input SHA-256: " << Mc3ds::Sha256(code) << "\n"
                  << "Candidate patched SHA-256: " << Mc3ds::Sha256(result.code) << "\n"
                  << "IPS bytes: " << ips.size() << "\n"
                  << "NOTE: candidate is not enabled in production; output hash requires independent review.\n";
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
