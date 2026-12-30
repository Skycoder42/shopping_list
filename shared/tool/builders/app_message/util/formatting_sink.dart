import 'dart:async';
import 'dart:convert';
import 'dart:io';

class FormattingSink(
  final Process _proc,
  final StreamSubscription<void> _errSub,
  final List<String> _errors,
) implements IOSink {
  final _completer = Completer<void>();

  static Future<FormattingSink> create(File file) async {
    final proc = await Process.start('clang-format', [
      '--fail-on-incomplete-format',
      '--assume-filename',
      file.path,
    ]);

    final errors = <String>[];
    // ignore: cancel_subscriptions false positive
    final errSub = proc.stderr
        .transform(systemEncoding.decoder)
        .transform(const LineSplitter())
        .listen(errors.add);
    unawaited(proc.stdout.pipe(file.openWrite()));

    return FormattingSink(proc, errSub, errors);
  }

  @override
  Encoding get encoding => _proc.stdin.encoding;

  @override
  set encoding(Encoding encoding) => _proc.stdin.encoding = encoding;

  @override
  void add(List<int> data) => _proc.stdin.add(data);

  @override
  void addError(Object error, [StackTrace? stackTrace]) =>
      _proc.stdin.addError(error, stackTrace);

  @override
  Future<dynamic> addStream(Stream<List<int>> stream) =>
      _proc.stdin.addStream(stream);

  @override
  void write(Object? object) => _proc.stdin.write(object);

  @override
  void writeAll(Iterable<dynamic> objects, [String separator = '']) =>
      _proc.stdin.writeAll(objects, separator);

  @override
  void writeCharCode(int charCode) => _proc.stdin.writeCharCode(charCode);

  @override
  void writeln([Object? object = '']) => _proc.stdin.writeln(object);

  @override
  Future<dynamic> flush() => _proc.stdin.flush();

  @override
  Future<dynamic> get done => _completer.future;

  @override
  Future<dynamic> close() {
    if (!_completer.isCompleted) {
      _completer.complete(_close());
    }
    return _completer.future;
  }

  Future<void> _close() async {
    await _proc.stdin.close();
    await _errSub.cancel();

    if (await _proc.exitCode case final exitCode when exitCode != 0) {
      throw FormatException(
        'clangd-format failed($exitCode). '
        'Errors:\n  ${_errors.join('\n  ')}',
      );
    }
  }
}

extension FileX on File {
  Future<IOSink> openWriteFormatted() => FormattingSink.create(this);
}
