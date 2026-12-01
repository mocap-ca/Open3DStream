Utilities
=========

.. doxygenfunction:: GetTime

Math
----

- :ref:`exhale_class_classO3DS_1_1Vector3`
- :ref:`exhale_class_classO3DS_1_1Vector4`
- :ref:`exhale_class_classO3DS_1_1Matrix`

Apps
----

**FbxStream**

Broadcasts an FBX file playing on a loop, which is useful for testing
connectivity. It publishes with ``AsyncPublisher``. Needs the FBX SDK.

.. code-block:: none

   fbxstream file.fbx url

**SubscribeTest**

Receives packets and prints the name of each subject. Each packet is also
written to ``data.<n>.dat``.

.. code-block:: none

   subscribetest protocol url

Protocol can be ``sub``, ``client`` or ``server``.

See ``apps/FbxStream/main.cpp`` and ``apps/SubscribeTest/main.cpp``.
