# ReCaver 1.4 SDK candidate baseline

Source checkpoint: CaverEngine b0e26abafdb8e3437dbcb4820b0046642145d503, release build 36. This is a local qualification checkpoint, not evidence that a candidate is published. See the existing [1.3 release baseline](RELEASE-1.3.md) and official distribution for currently available releases.

- PRISM: scoped GUI materials and compositor modes; see [GUI materials](GUI_MATERIALS.md).
- NEXUS: native input actions; see [Input actions](INPUT_ACTIONS.md).
- AEGIS: policy and versioned extension capability negotiation; see [Security policy](SECURITY_POLICY.md). Protected mode does not sandbox arbitrary native code. Developer credentials and private issuer tools are not part of distribution.
- FORGE: optional authored static ground render preparation, default off, restart required; original mesh topology APIs retained. Not applicable to POD, GLB, procedural or skinned meshes. No proven frame-rate gain.
- Vulkan lifetime repair independent of FORGE and always active in the corrected Vulkan implementation.
- Native extensions, RCS exact resolution and standalone operation remain supported. Capability negotiation, not exact engine/launcher version locking. ExternalSessionV1/V2 retained; test deployed integrations against exact builds.
- Public Vulkan structs and declarations now match current engine (including new per-material GUI pipelines and surface APIs). Recompile consumers of changed native structs; no blanket cross-version ABI guarantee.

Separate native Windows and Android qualification remains pending until tested; no new public download links are implied.
