package org.grammarscope.linpipe

import android.util.Log
import com.bbou.coroutines.Task
import org.linpipe.JNI

/**
 * Loader
 */
class Loader : Task<String?, Void?, Long?>() {

    init {
        val v = JNI.version()
        Log.d(TAG, "JNI version ${Integer.toHexString(v)}" )
    }

    override suspend fun doJob(params: String?): Long? {
        try {
            val handle = JNI.load("$params/model.linpipe")
            return if (handle != 0L) {
                handle
            } else null
        } catch (e: Exception) {
            Log.e(TAG, "Failed to load $params", e)
        }
        return null
    }

    companion object {

        private const val TAG = "Loader"
    }
}
