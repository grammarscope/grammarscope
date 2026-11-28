package org.grammarscope.service.server.bound.linpipe

import kotlinx.coroutines.launch
import org.depparse.Sentence
import org.grammarscope.result.Parceler
import org.grammarscope.service.server.BoundService
import org.grammarscope.linpipe.LinPipeEngine

class LinPipeBoundService : BoundService<Array<Sentence>>() {

    private lateinit var linPipeEngine: LinPipeEngine

    override fun onCreate() {
        super.onCreate()

        linPipeEngine = LinPipeEngine(this.applicationContext)
        linPipeEngine.isEmbedded = true
        provider = linPipeEngine
        parceler = Parceler()

        serviceScope.launch {
            linPipeEngine.loadAsync(linPipeEngine.modelDir.absolutePath)
        }
    }

    override fun onDestroy() {
        linPipeEngine.unload()
        super.onDestroy()
    }
}
