# Scrapcode Modular for VCV Rack

Scrapcode Modular is one Rack 2 plugin containing five modules. Each module's name and short description below match its VCV Rack metadata.

These VCV Rack modules are ports of Scrapcode Modular's real hardware modules, available at [scrapcode.co.uk](https://scrapcode.co.uk).

## Modules

- [AXIOM - Euclidean Rhythm Generator](./AXIOM/README.md)
- [WONK - Quad Envelope Generator](./WONK/README.md)
- [QUATT - Multenuverter](./QUATT/README.md)
- [X - Compact Passive Multiple](./X/README.md)
- [ORAND - Passive Logic Gates](./ORAND/README.md)

## Build, test, and install

Run these commands from this directory, replacing the example path with the location of your Rack SDK:

```sh
RACK_DIR=/path/to/Rack-SDK make
RACK_DIR=/path/to/Rack-SDK make test
RACK_DIR=/path/to/Rack-SDK make install
```

The SDK's `dist` and `install` targets require the `zstd` command-line tool. The install target places the plugin in Rack's user plugin directory.

## Download and install

GitHub Releases provide `.vcvplugin` packages for Windows x64, Linux x64, macOS Intel x64, and macOS Apple Silicon ARM64. These are VCV Rack plugin packages, not standalone operating-system installers.

Download the package matching your operating system and CPU. To install it manually, close Rack, choose **Help > Open user folder** in Rack, and copy the `.vcvplugin` file into the matching `plugins-<OS>-<CPU>` folder (for example, `plugins-win-x64` or `plugins-mac-arm64`). Rack extracts the package when it starts; restart Rack after copying it.

Releases are built automatically when a version tag is pushed. The tag must match the versions in `plugin.json` and the Makefile, for example `v2.0.15`.

## Shared behavior

Each module offers Classic and Blackout faceplates in its right-click menu. Rack's **View > Use dark panels if available** preference selects the Blackout artwork regardless of the saved faceplate choice.

AXIOM's display and module LED brightness updates are limited to 60 Hz. Audio processing and Rack's global rendering frame rate are unchanged.

The combined plugin slug is `scrapcode-modular`. Module slugs remain unchanged. Existing patches that reference the previous plugin slugs (`scrapcode-axiom`, `scrapcode-wonk`, `scrapcode-quatt`, `scrapcode-x`, or `scrapcode-orand`) need their plugin identifier migrated to `scrapcode-modular`.

## License

This plugin and its five modules are licensed under the GNU General Public License, version 3 or (at your option) any later version. See [LICENSE.txt](./LICENSE.txt).

See [CHANGELOG.md](./CHANGELOG.md) for release history.
