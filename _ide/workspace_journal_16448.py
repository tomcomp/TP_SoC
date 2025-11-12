# 2025-11-04T14:37:21.228757300
import vitis

client = vitis.create_client()
client.set_workspace(path="TP_ublaze_3IS")

advanced_options = client.create_advanced_options_dict(dt_overlay="0")

platform = client.create_platform_component(name = "my_platform",hw_design = "$COMPONENT_LOCATION/../ublaze_system_wrapper.xsa",os = "standalone",cpu = "microblaze_0",domain_name = "standalone_microblaze_0",generate_dtb = False,advanced_options = advanced_options,compiler = "gcc")

comp = client.create_app_component(name="test_IP",platform = "$COMPONENT_LOCATION/../my_platform/export/my_platform/my_platform.xpfm",domain = "standalone_microblaze_0")

platform = client.get_component(name="my_platform")
status = platform.build()

comp = client.get_component(name="test_IP")
comp.build()

status = platform.build()

client.delete_component(name="test_IP")

client.delete_component(name="componentName")

status = platform.build()

comp = client.create_app_component(name="hello_world",platform = "$COMPONENT_LOCATION/../my_platform/export/my_platform/my_platform.xpfm",domain = "standalone_microblaze_0",template = "hello_world")

status = platform.build()

comp = client.get_component(name="hello_world")
comp.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

domain = platform.get_domain(name="standalone_microblaze_0")

status = domain.regenerate()

status = platform.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

status = platform.build()

comp.build()

comp.build()

comp.build()

status = domain.regenerate()

vitis.dispose()

