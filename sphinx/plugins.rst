=======
Plugins
=======

Unreal Engine
-------------

``plugins/unreal`` is a Live Link source plugin, provided as source. It is being
brought up to date for Unreal Engine 5.3 and later.

MotionBuilder
-------------

``plugins/mobu`` is a device plugin that streams MotionBuilder data. It is built
for each installed MotionBuilder version found (set ``O3DS_BUILD_MOBU=OFF`` to
skip). Versions from 2024 onwards use the ``ORSDK<version>`` product define.

Maya
----

``plugins/maya`` is not maintained and is off by default
(``O3DS_BUILD_MAYA``).
