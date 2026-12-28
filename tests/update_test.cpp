#include "PluginUpdate.hpp"

#include <cassert>
#include <iostream>

int main() {
    using namespace perlin::mods;

    // Semver parsing
    {
        auto v = ParseSemver("v0.2.3");
        assert(v && v->core[0] == 0 && v->core[1] == 2 && v->core[2] == 3 && v->prerelease.empty());

        auto v2 = ParseSemver("1.4");
        assert(v2 && v2->core[0] == 1 && v2->core[1] == 4 && v2->core[2] == 0);

        auto pre = ParseSemver("v1.0.0-beta.2+build.99");
        assert(pre && pre->core[0] == 1 && pre->core[1] == 0 && pre->core[2] == 0 && pre->prerelease == "beta.2");

        assert(!ParseSemver(""));
        assert(!ParseSemver("v"));
        assert(!ParseSemver("abc"));
        assert(!ParseSemver("1.2.3.4"));
        assert(!ParseSemver("1.2."));
        assert(!ParseSemver("1.0.0-"));
    }

    // Semver comparison
    {
        assert(IsNewerVersion("v0.2.4", "0.2.3"));
        assert(IsNewerVersion("1.0.0", "0.9.9"));
        assert(!IsNewerVersion("0.2.3", "v0.2.3"));
        assert(!IsNewerVersion("0.2.2", "0.2.3"));
        assert(IsNewerVersion("1.0.0", "1.0.0-beta.1"));
        assert(!IsNewerVersion("1.0.0-beta.1", "1.0.0"));
        assert(IsNewerVersion("1.0.0-beta.10", "1.0.0-beta.2"));
    }

    // URL validation
    {
        assert(ValidateUpdateUrl("https://api.github.com/repos/jash1an/perlex/releases/latest"));
        assert(IsGitHubReleasesUrl("https://api.github.com/repos/jash1an/perlex/releases/latest"));
        assert(ValidateUpdateUrl("https://example.com/mod/update.json"));
        assert(!IsGitHubReleasesUrl("https://example.com/mod/update.json"));

        assert(!ValidateUpdateUrl("http://api.github.com/repos/jash1an/perlex/releases/latest"));
        assert(!ValidateUpdateUrl("https://localhost/releases/latest"));
        assert(!ValidateUpdateUrl("https://127.0.0.1/releases/latest"));
        assert(!ValidateUpdateUrl("https://192.168.1.10/releases/latest"));
        assert(!ValidateUpdateUrl("https://10.0.0.1/releases/latest"));
        assert(!ValidateUpdateUrl("https://user:pass@api.github.com/repos/a/b/releases/latest"));
        assert(!ValidateUpdateUrl("https://example.com/bad url.json"));
        assert(!ValidateUpdateUrl(""));
    }

    // Asset matching
    {
        assert(MatchReleaseAsset("perlex.perlinmod", "perlex"));
        assert(MatchReleaseAsset("perlex-0.2.4.perlinmod", "perlex"));
        assert(MatchReleaseAsset("perlex_android.perlinmod", "perlex"));
        assert(MatchReleaseAsset("Perlex-Android.perlinmod", "perlex-android"));
        assert(!MatchReleaseAsset("perlex.zip", "perlex"));
        assert(!MatchReleaseAsset("other.perlinmod", "perlex"));
        assert(MatchReleaseAsset("custom-name.perlinmod", "perlex", "custom-name.perlinmod"));
        assert(!MatchReleaseAsset("perlex.perlinmod", "perlex", "custom-name.perlinmod"));
    }

    // SHA-256 digest parsing
    {
        const std::string hex = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
        auto d = ParseSha256Digest("sha256:" + hex);
        assert(d && *d == hex);
        auto d2 = ParseSha256Digest(hex);
        assert(d2 && *d2 == hex);
        assert(!ParseSha256Digest("sha256:tooshort"));
        assert(!ParseSha256Digest("md5:" + hex));
    }

    std::cout << "update_test: ok\n";
    return 0;
}
