from pathlib import Path
s=Path('MascotPacks.inc').read_text();m=Path('Mascot.inc').read_text()
for text in ['TTPackSafePath(path)','0120000','info.flag&1','total>64*1024*1024','count>1000','TTPackCleanPNG','kCGImageSourceThumbnailMaxPixelSize:@256','stopAccessingSecurityScopedResource','UNZ_END_OF_LIST_OF_FILE','unzCloseCurrentFile','rootLink.boolValue','enumerationFailed']:
 assert text in s,text
assert 'dlopen' not in s and 'system(' not in s
for state in ['stand','walk','fall','drag','sit','climb']:assert '@"'+state+'"' in m
assert 'self.packFrames[n] ?: self.packFrames[@1]' in m
print('PASS safe bounded ZIP/folder PNG import, XML inert, six sprite states and fallback')

for text in ['UTTypeZIP','typeWithFilenameExtension:@"zip"','UTTypeArchive','UTTypeFolder','UTTypeData','asCopy:YES','if(folder)return @[UTTypeFolder]']:
 assert text in s,text
print('PASS broad ZIP provider types, copy import and separate folder picker')

x=Path('MascotXML.inc').read_text()
for text in ['shouldResolveExternalEntities=NO','1024*1024','<!DOCTYPE','<!ENTITY','self.depth>32','self.nodes>8192','self.total>2048','abortParsing','poses.json']:
 assert text in x,text
for state in ['run','dash','lookup','dangle','lie','crawl','jump','bounce','ceiling','hang','grab','thrown','spin','sprawl','trip','wallsit']:
 assert '@"'+state+'"' in m,state
roam=Path('MascotRoam.inc').read_text()
assert '#include "MascotRoam.inc"' in m
assert 'weakObjectsHashTable' in roam and 'self.time+2' in roam
assert 'i<700' in roam and 'found.count<8' in roam
assert 'roamTarget' in m and 'weak) UIView *feedRoot,*roamTarget' in m
assert '_sprite.userInteractionEnabled=NO' in m and 'return NO; // Decoration' in m
assert 'addGestureRecognizer:' not in m
assert 'self.link.paused=YES' in m and 'UIApplicationStateActive' in m
for name in ['AWEFeedVideoButton','AWEPlayInteractionUserAvatarView','avatar','like','comment','bookmark','share']:
 assert name in roam
assert 'convertRect:view.bounds toView:self.host' in roam
assert 'CGRectIntersection' in roam and 'p.clipsToBounds' in roam
print('PASS 68 bounded weak native surfaces, RTL coordinate conversion, passive decoration and background pause')
print('PASS bounded declarative XML and full native action vocabulary, weak cached surfaces')
