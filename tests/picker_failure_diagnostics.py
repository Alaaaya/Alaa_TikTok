"""Bounded, best-effort UIKit/CoreSimulator evidence for failed fixtures."""
import pathlib
import subprocess
import sys

output = pathlib.Path('settings-shots')
output.mkdir(exist_ok=True)
udid = sys.argv[1]
predicate = ('process == "Reference69" OR process == "JokerPreview" OR process == "AlaaLaunchSmoke" OR process CONTAINS[c] "ColorPicker" '
             'OR subsystem BEGINSWITH "com.apple.UIKit" '
             'OR subsystem CONTAINS[c] "CoreSimulator" '
             'OR process == "SpringBoard" OR process == "runningboardd"')
commands = {
    'picker-simulator-unified.log': ['xcrun', 'simctl', 'spawn', udid, 'log', 'show',
                                   '--last', '5m', '--style', 'compact', '--info',
                                   '--debug', '--predicate', predicate],
    'picker-host-unified.log': ['log', 'show', '--last', '5m', '--style', 'compact',
                              '--info', '--predicate',
                              'subsystem CONTAINS[c] "CoreSimulator" OR process CONTAINS[c] "Simulator"'],
}
for name, command in commands.items():
    with (output / name).open('w') as stream:
        try:
            result = subprocess.run(command, stdout=stream, stderr=subprocess.STDOUT,
                                    timeout=35, check=False)
            stream.write(f'\nDiagnostic command exit={result.returncode}\n')
        except (subprocess.TimeoutExpired, OSError) as error:
            stream.write(f'\nDiagnostic incomplete: {error}\n')
# Only recent relevant reports; cap count and bytes independently of report size.
reports = pathlib.Path.home() / 'Library/Logs/DiagnosticReports'
with (output / 'picker-crash-reports.log').open('wb') as stream:
    try:
        candidates = [p for p in reports.iterdir() if p.is_file() and
                      any(term in p.name.lower() for term in
                          ('reference69', 'joker', 'alaalaunch', 'colorpicker', 'springboard', 'simulator'))]
        for path in sorted(candidates, key=lambda p: p.stat().st_mtime, reverse=True)[:8]:
            stream.write(f'\nReport {path.name}\n'.encode())
            with path.open('rb') as report:
                report.seek(max(0, path.stat().st_size - 16000))
                stream.write(report.read(16000))
    except OSError as error:
        stream.write(f'\nReports unavailable: {error}\n'.encode())
