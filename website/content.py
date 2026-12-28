from pages import *

def developer(headers):
    return heading('Developer library','Modding SDK','Start with a Lua script or compile a native library. The SDK targets Swordigo 1.4.13 and compatible ReCaver builds.')+f'''
    <nav class="toc"><a href="#quick">First project</a><a href="#native">Native lifecycle</a><a href="#extension">Input &amp; GUI</a><a href="#api">API index</a></nav>
    <div class="copy">
    <h2 id="quick">01 · Get the public SDK</h2>
    <p>Use Git and a C11 compiler with Make on Linux. The SDK includes headers and examples. Obtain a compatible engine and game resources separately.</p>
    {code('git clone https://github.com/TheAevoraLabs/ReCaver-SDK.git'+chr(10)+'cd ReCaver-SDK')}
    <p>To start without a native compiler, package the {doc('examples/lua/engine-info/scripts/init.lua','Engine Info example')}. It checks for the Lua backend API before printing the backend and version.</p>
    {code('(cd examples/lua/engine-info && zip -r ../../../engine-info.zip mod.toml scripts)')}
    <p>Import the ZIP in Waygate, launch its new profile and check the engine log for <code>[Engine Info]</code>. See {doc('docs/LUA.md','Lua integration')}.</p>
    <h2 id="native">02 · Compile a native mod</h2>
    <p>From the repository root, build the supplied {doc('examples/c/prohook_c_mod/src/prohook_mod.c','ProHook example')} for Linux x86-64. Read its detour before enabling the mod.</p>
    {code('make -C examples/c/prohook_c_mod'+chr(10)+'(cd examples/c/prohook_c_mod && zip ../../../prohook.zip mod.toml libprohook_c_mod.so)')}
    <p>The host loads the library declared in the manifest, calls <code>recaver_mod_init</code> and later calls <code>recaver_mod_shutdown</code>. Keep the original trampoline for intercepted calls. Unregister callbacks and release your own hook handles during shutdown. Prefer {doc('docs/EVENTS.md','events')} for ordinary frame and scene notifications.</p>
    <p>{doc('docs/COMPILING.md','Compiler and Android NDK instructions')} · {doc('docs/HOOKING.md','NativeHook and ProHook')}</p>
    <h2>03 · Package for the correct ABI</h2>
    <p>Keep the manifest and shared resources at the ZIP root. Separate native libraries by host for a multi-platform package. Use this layout when no single manifest-wide library path is needed.</p>
    {code('mod.toml\nscripts/init.lua\nresources/\nlibraries/linux-x86_64/libexample.so\nlibraries/windows-x64/example.dll\nlibraries/arm64-v8a/libexample.so\nlibraries/armeabi-v7a/libexample.so')}
    <p>Validate host calling conventions, object lifetime and the C++ runtime before using engine types. On Windows, check the RCS symbol provider for your exact engine. A matching symbol name alone cannot establish layout compatibility.</p>
    <p>{doc('docs/PACKAGING.md','Packaging')} · {doc('docs/WINDOWS-ABI.md','Windows ABI')} · {doc('docs/SECURITY_POLICY.md','AEGIS policy')}</p>
    <h2 id="extension">04 · Extend input and rendering</h2>
    <p>Check for versioned capabilities at runtime. The 1.4 SDK includes NEXUS input registration and PRISM GUI material interfaces. Keep a fallback for hosts that lack them.</p>
    <p>{doc('examples/cpp/native_input_action/README.md','Native action example')} · {doc('docs/INPUT_ACTIONS.md','Input actions')} · {doc('docs/GUI_MATERIALS.md','GUI materials')}</p>
    </div><section id="api"><h2>Header index</h2>'''+filters('Find a header or subsystem',{})+'<div class="api">'+''.join(f'<a data-entry href="{GH}/blob/main/{h(p)}">{h(p.removeprefix("include/caver/"))}</a>' for p in headers)+'</div></section>'

def articles():
    yield 'engine','ReCaver engine','Compare Nightly and Light and explore the native engine.',heading('Engine field guide','ReCaver','A community reconstruction of the native Caver runtime for Swordigo. The game data stays separate from the executable.')+f'''
    <div class="grid two">{feature('sword','Nightly','Use Vulkan or programmable OpenGL. Choose this edition for mods that depend on modern rendering services. Confirm the required build with the author.','downloads.html','Nightly packages')}
    {feature('gate','Light','Uses fixed-function OpenGL for older hardware. Check which engine services a mod requires before changing edition.','downloads.html','Light packages')}</div>
    <div class="copy"><h2>Scenes and components</h2><p>The native C++ runtime manages scene objects and their components. A mod can react to scene events, change presentation or provide a custom controller. Scene-owned handles expire when the scene is destroyed.</p>
    <h2>Physics and world building</h2><p>RuntimeGround provides shared strip templates for floors and ceilings. RuntimeLiquid supplies animated surfaces. In 3D sessions, optional body filtering can change how a character interacts with a particular rigid body. Check each host before relying on a 3D service.</p>
    <h2>Scripts and extensions</h2><p>Lua 5.1 and LuaJIT support scripts. Native extensions can use the event bus, NativeHook or the ProHook C interface. RCS resolves symbols for specific builds. Recompile code that depends on changed native layouts.</p>
    <h2>Session infrastructure</h2><p>The ExternalSession interfaces expose evolving integration points for multiplayer tools. A mod and its peers must agree on the engine and protocol. Full campaign parity across builds remains unproven.</p>
    {doc("docs/ARCHITECTURE.md","SDK architecture")} · {doc("docs/RELEASE-1.4.md","1.4 SDK baseline")} · {link("sdk.html","Developer guide →")}</div>'''
    yield 'ecosystem','Ecosystem','Launchers, compatibility runtimes and authoring tools.',heading('Project directory','The ecosystem','Launchers manage the game files. Engines run them. The editor and SDK help you build new content.')+f'''
    <div class="grid two">{feature("gate","Waygate","Desktop launcher for Windows and Linux. Manage profiles, game assets and mod ZIPs independently of the selected runtime.",WAY,"Waygate repository")}
    {feature("phone","ReLaunch","The Android launcher is also distributed as Aevora Launcher. Its stable and beta catalogs can have different lifetimes.","downloads.html","Android channels")}
    {feature("sword","Swordfare Legacy","Linux only in Waygate. Runs the original Android ARM64 engine in a reconstructed environment. Requires the stock library from your own copy.",WAY,"Legacy instructions")}
    {feature("box","Ruby Studio","Desktop scene and mod editor for Windows and Linux in the RubyNeo project. The public Qt 6 editor shell depends on a separate engine. Ruby Touch is its Android counterpart.",RUBY,"Editor source")}
    {feature("code","ReCaver SDK","Headers, examples and documentation for C11, C++14, Rust and Lua developers. Check the target ABI for every package.","sdk.html","Developer guide")}
    {feature("book","Aevora Store","The same signed listings consumed by Waygate, with mod-specific compatibility information.","store.html","Browse mods")}</div>
    <h2>Inside Waygate</h2><p>Open either launcher screenshot at full size. These images show the interface at the time of capture. Use the Store for current listings.</p><div class="grid two">
    <figure><a href="waygate.webp"><img src="waygate.webp" loading="lazy" alt="Waygate home showing a Swordigo launch profile"></a><figcaption>Profile and launch controls</figcaption></figure>
    <figure><a href="store.webp"><img src="store.webp" loading="lazy" alt="Waygate Store with the mod list and search field"></a><figcaption>Discovering mods in the launcher</figcaption></figure></div>'''
    yield 'guide','Installation','Install ReCaver, import game resources and troubleshoot launch problems.',heading('Player guide','Installation','Use a legally obtained copy of Swordigo. Keep the original APK or extracted resources available and back up your saves before switching engines.')+f'''
    <nav class="toc"><a href="#desktop">Waygate</a><a href="#standalone">Standalone</a><a href="#android">Android</a><a href="#mods">Mods</a><a href="#issues">Troubleshooting</a></nav>
    <div class="copy"><h2 id="desktop">Waygate on desktop</h2><ol>
    <li>Download the launcher for your system. Extract the entire ZIP into a writable folder. Keep the included runner and companion libraries together.</li>
    <li>Start Waygate. In <strong>Settings → Engine &amp; display</strong> choose Nightly or Light. Use a managed install or register a trusted, extracted engine in external mode.</li>
    <li>Select <strong>Import Swordigo APK</strong> for a supported app bundle or select the existing assets directory. The launcher shares these resources across profiles.</li>
    <li>Choose your profile and press Play. The Linux Legacy option additionally requires the original ARM64 engine.</li></ol>
    <h2 id="standalone">Standalone ReCaver</h2><p>Download an engine ZIP rather than a launcher. Extract all files, including adjacent libraries and identity metadata. Locate the resources directory from your own installation. Replace the example path below with that directory.</p>
    <h3>Windows x86-64</h3><p>Open PowerShell in the extracted folder. Confirm the executable name before running the Nightly example.</p>{code(r'.\ReCaver-nightly.exe --assets "C:\Games\Swordigo\resources"')}
    <h3>Linux x86-64</h3><p>Open a terminal in the extracted directory. If the execute bit was lost, restore it for your own user.</p>{code('chmod u+x ./ReCaver-nightly\n./ReCaver-nightly --assets "$HOME/Games/Swordigo/resources"')}
    <p>For Light, substitute the executable from that archive. Check <code>--help</code> for the options your build supports.</p>
    <h2 id="android">ReLaunch on Android</h2><p>Check the APK channel, minimum API and release notes. Download from the official release and open the APK with the system installer. If prompted, grant installation permission only to the trusted installer for this step. Follow the launcher’s asset import prompts. Preserve app data and check package identity before updating.</p>
    <h2 id="mods">Installing mods</h2><p>In Waygate open Store, choose Details and Install ZIP. You can also import a trusted local mod ZIP into its own profile. In Mods choose Add to copy to test a combination separately. Confirm architecture, engine edition and required features. AEGIS cannot isolate arbitrary native code.</p>
    <h2 id="issues">Troubleshooting</h2>
    <details class="faq"><summary>Missing scenes, textures or music</summary>Check that you selected the extracted resources folder, not the engine folder. Import the complete, legally obtained game bundle again if resources are missing.</details>
    <details class="faq"><summary>Black screen or Vulkan startup error</summary>Check the renderer supported by the GPU and driver. Try a supported OpenGL backend or the Light edition. Record the renderer and engine build in your report.</details>
    <details class="faq"><summary>Native module fails to load</summary>Check CPU architecture, transitive libraries and exact symbol provider. Leave all companion files in place. Test a clean profile before enabling one mod at a time.</details>
    <details class="faq"><summary>Expired feed or checksum mismatch</summary>Stop installation. Refresh the official feed and compare the downloaded file with the published SHA-256. Wait for a current catalog if the feed expired. Do not disable signature checks.</details>
    <p>{link(GH+"/issues","Report a reproducible SDK issue ↗")}</p></div>'''
    yield 'about','About Aevora Labs','Independent community tools for Swordigo players and developers.',heading('Community','Aevora Labs','Independent developers working on Swordigo compatibility, scene authoring and native modding.')+f'''
    <div class="copy"><h2>Keeping the tools connected</h2><p>The SDK’s 1.0 release collected native mod interfaces and examples. The 1.2 line added runtime ground and liquid facilities. The 1.3 baseline documents engine and launcher compatibility. The 1.4 SDK describes new input, GUI material and session policy interfaces.</p>
    <p>Waygate, ReLaunch and ReCaver ship independently. Choose software by its platform and capabilities. Check the {link("releases.html","release archive")} for the qualification notes that apply to each package.</p>
    <h2>Contribute a useful report</h2><p>Include the product, build number, architecture, renderer and steps to reproduce the problem. Compare a clean profile with the affected profile. Remove account identifiers, tokens and private paths from logs.</p>
    <p>{link(GH+"/issues","SDK issues ↗")} · {link(WAY,"Waygate ↗")} · {link("https://github.com/TheAevoraLabs","Aevora Labs on GitHub ↗")}</p>
    <h2>Game ownership</h2><p>Swordigo is a game by Touch Foo. This independent community project does not claim affiliation with Touch Foo. Downloading an engine, launcher or mod does not provide ownership of the original game.</p></div>'''
    yield 'credits','Credits','Artwork, type and data sources.',heading('Colophon','Credits & licenses','The site uses previously published Aevora project media and open-license type.')+f'''
    <div class="copy"><p>Waygate dusk artwork and launcher screenshots from {link(WAY,"Caver Waygate")} · {link("Waygate-COPYING.txt","GPL-3.0 license")}. Screenshots were resized for the web. The cavern scene links to the original {link("https://github.com/TheAevoraLabs/RubyTouch","Ruby Touch")} promotional screenshot. Store icons come from the signed Aevora Store listings. All underlying game rights remain with their respective owners.</p>
    <p>Bree Serif from {link("https://github.com/google/fonts/tree/main/ofl/breeserif","Google Fonts")} · {link("OFL.txt","SIL Open Font License")}. Navigation icons and crest are inline SVG.</p>
    <p>Release records from {link(GH+"/releases","ReCaver SDK releases")}. Package selection follows the signed catalogs under {link(ORIGIN+"update/","Aevora Launcher updates")}.</p></div>'''
