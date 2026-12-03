# Mirsa Inspector

Standalone local inspection dylib, not the TikTok tweak. Build only the inspector-dec3 branch using Build Alaa_TikTok workflow_dispatch (the branch version builds MirsaInspector, with no builds-branch publishing).

On supported TikTok bundle identifiers, collection starts five seconds after load. Hold three fingers anywhere in a visible window for 1.2 seconds to repeat. A small Arabic confirmation button opens the system share sheet. On iPad the sheet is anchored to that button.

The report is atomically overwritten at Documents/MirsaInspector/MirsaInspector.json, excluded from backup, with iOS file protection. It includes only allowlisted bundle metadata, runtime declarations for TikTok/AWE/BDS/IES class prefixes (instance and class methods, direct ivars, direct properties), foreground window trees, controller children/presentations, and the most recent 300 observed URL-session factory calls.

Privacy: no uploading, listeners, credentials, headers, cookies, bodies, keychain reads, ivar values, filesystem browsing, or arbitrary method invocation. All URL queries, fragments and userinfo are removed. Path segments not on a fixed route-name allowlist are replaced. Text fields and text views, including descendants, are redacted. Visible labels and button titles (up to 512 characters each) and accessibility labels may contain personal content. Review JSON before sharing. Share only to a destination you choose. Runtime type declarations are metadata, not object values.

Network observation covers data/download factories on the shared session's concrete runtime class, which is normally also used by ephemeral/configured sessions. It cannot guarantee coverage of subclass overrides, upload factories, NSURLSession internals, already-created tasks, CFNetwork, WebKit, native sockets or proprietary stacks. Delegating factories can duplicate a request. Requests are observed at creation, not proof of successful transmission.

UI traversal runs on the main queue and is bounded to 12,000 nodes and depth 60. Class declarations are captured on a utility queue. Collections are serialized. Actual app getters can still block or throw; exceptions during window inspection are reported. Hooks and gestures need device testing. Builds verify arm64 and arm64e via Apple's lipo, verify ad-hoc signing and produce SHA256. A successful compile does not establish runtime compatibility with any particular TikTok release.

No changes to the builds branch or existing tweak are required. Do not combine with another inspector using these same Objective-C class/category names.
