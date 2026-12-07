# Scrapcode Modular for VCV Rack

Scrapcode Modular is a Rack 2 plugin containing ports of the Scrapcode Modular hardware module lineup, available at [scrapcode.co.uk](https://scrapcode.co.uk).

## Modules

- [AXIOM - Euclidean Rhythm Generator](./AXIOM/README.md)
- [WONK - Quad Envelope Generator](./WONK/README.md)
- [QUATT - Multenuverter](./QUATT/README.md)
- [X - Compact Passive Multiple](./X/README.md)
- [ORAND - Passive Logic Gates](./ORAND/README.md)

If you have any questions or problems, please contact info@scrapcode.co.uk

![Scrapcode Modules](<res/Scrapcode Modular VCV.png>)

## Download and installation

Download the package matching your operating system and CPU from the most recent Release. To install it manually, close Rack, choose **Help > Open user folder** in Rack, and copy the `.vcvplugin` file into the matching `plugins-<OS>-<CPU>` folder (for example, `plugins-win-x64` or `plugins-mac-arm64`). Rack extracts the package when it starts; restart Rack after copying it.


## Alternative faceplates

Each module offers Classic and Blackout faceplate options in its right-click menu.  Choosing one of these will override Rack's **View > Use dark panels if available** preference, which will otherwise select the Blackout panel when active, and Classic when not active.

This behaviour is shared across all Scrapcode modules by default, but their settings can be unlinked by unchecking "Apply to all Scrapcode modules" in the right-click menu.


## License

This plugin and its five modules are licensed under the GNU General Public License, version 3 or (at your option) any later version. See [LICENSE.txt](./LICENSE.txt).

See [CHANGELOG.md](./CHANGELOG.md) for release history.
