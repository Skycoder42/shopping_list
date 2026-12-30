class IndentedSink(final StringSink _sink, final int indentation)
    implements StringSink {
  var _indentNext = true;

  @override
  void write(Object? object) => _sinkWithIndent.write(object);

  @override
  void writeAll(Iterable<dynamic> objects, [String separator = '']) =>
      _sinkWithIndent.writeAll(objects, separator);

  @override
  void writeCharCode(int charCode) => _sinkWithIndent.writeCharCode(charCode);

  @override
  void writeln([Object? object = '']) {
    _sinkWithIndent.writeln(object);
    _indentNext = true;
  }

  void writeIndent() =>
      _sinkWithIndent.writeAll(List.filled(indentation, '  '));

  StringSink get _sinkWithIndent {
    if (_indentNext) {
      _indentNext = false;
      writeIndent();
    }
    return _sink;
  }
}

extension StringSinkX on StringSink {
  IndentedSink get indent => switch (this) {
    IndentedSink(_sink: final sink, :final indentation) => IndentedSink(
      sink,
      indentation + 1,
    ),
    final sink => IndentedSink(sink, 1),
  };
}
