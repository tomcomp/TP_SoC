# 2025-11-04T19:32:21.489692300
import vitis

client = vitis.create_client()
client.set_workspace(path="TP_ublaze_3IS")

platform = client.get_component(name="my_platform")
status = platform.build()

domain = platform.get_domain(name="standalone_microblaze_0")

status = domain.regenerate()

comp = client.get_component(name="hello_world")
comp.build()

comp.build()

comp = client.create_app_component(name="Test_SEG7",platform = "$COMPONENT_LOCATION/../my_platform/export/my_platform/my_platform.xpfm",domain = "standalone_microblaze_0")

vitis.dispose()

