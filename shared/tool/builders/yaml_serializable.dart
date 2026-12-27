import 'package:json_annotation/json_annotation.dart';

import 'package:meta/meta_meta.dart';

@Target({.constructor})
class const YamlSerializable() extends JsonSerializable {
  this : super(anyMap: true, disallowUnrecognizedKeys: true);
}

const yamlSerializable = YamlSerializable();
