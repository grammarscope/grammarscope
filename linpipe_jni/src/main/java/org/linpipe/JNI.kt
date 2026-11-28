/*
 * Copyright (c) 2026. Bernard Bou <1313ou@gmail.com>.
 */

package org.linpipe

import org.depparse.Sentence

object JNI {

    fun init() {
        System.loadLibrary("linpipe_inference")
        System.loadLibrary("linpipe_jni")
    }

    external fun version(): Int
    external fun modelPath(): String
    external fun load(modelPath: String): Long
    external fun unload(handle: Long)

    external fun parse(handle: Long, inputTexts: Array<String>): Array<Sentence>
}
