import 'package:freezed_annotation/freezed_annotation.dart';

import '../../yaml_serializable.dart';
import 'app_message_field.dart';

part 'app_message_config.freezed.dart';
part 'app_message_config.g.dart';

@freezed
sealed class AppMessageConfig with _$AppMessageConfig {
  @yamlSerializable
  const factory({
    required String watchOut,
    required String watchConfig,
    @Default(256) int maxStringSize,
    @Default({}) AppMessageTarget watchMessages,
    @Default({}) AppMessageTarget appMessages,
  }) = _AppMessageConfig;

  factory fromYaml(Map<dynamic, dynamic>? json) =>
      _$AppMessageConfigFromJson(json!);
}

typedef AppMessageTarget = Map<String, AppMessageGroup>;

typedef AppMessageGroup = Map<String, AppMessage>;

typedef AppMessage = Map<String, AppMessageField>;
