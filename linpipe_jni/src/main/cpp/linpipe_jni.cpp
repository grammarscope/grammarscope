/* Copyright 2026
 * Bernard Bou
 * 1313ou@gmail.com */

#include <jni.h>

#include <cstdlib>
#include <string>
#include <vector>
#include <iostream>
#include <unistd.h>

#ifdef __ANDROID__
#include <android/log.h>
#define LOG_TAG    "LINPIPE_JNI"
#define LOGD(...)  __android_log_print(ANDROID_LOG_DEBUG,LOG_TAG,__VA_ARGS__)
#else
#include <cstdio>
#define LOG_TAG    "LINPIPE_JNI"
#define LOGD(...)  fprintf(stderr, "[DEBUG] " LOG_TAG ": " __VA_ARGS__)
#endif

#include "linpipe_glue/glue.h"

using namespace std;

extern const char kIllegalStateException[] = "java/lang/IllegalStateException";

constexpr char sentenceClass[] = "org/depparse/Sentence";
constexpr char tokenClass[] = "org/depparse/Token";
constexpr char sentenceCtor[] = "(Ljava/lang/String;II[Lorg/depparse/Token;Ljava/lang/String;)V";
constexpr char tokenCtor[] = "(IILjava/lang/String;IILjava/lang/String;Ljava/lang/String;ILjava/lang/String;I)V";

// C H E C K   H E L P E R S

template <typename T>
static T CheckNotNull(JNIEnv* env, T&& t)
{
    if (t == nullptr)
    {
        env->ThrowNew(env->FindClass(kIllegalStateException), "");
        return nullptr;
    }
    return std::forward<T>(t);
}

// S P L I T

static void split(const string& s, const char c, vector<string>& v)
{
    string::size_type i = 0;
    string::size_type j = s.find(c);
    while (j != string::npos)
    {
        v.push_back(s.substr(i, j - i));
        i = ++j;
        j = s.find(c, j);
        if (j == string::npos)
            v.push_back(s.substr(i, s.length()));
    }
}

// F R O M   J A V A

extern
vector<string> jniStringArrayToVector(JNIEnv* env, jobjectArray string_array)
{
    const int count = env->GetArrayLength(string_array);
    vector<string> result;
    for (int i = 0; i < count; i++)
    {
        const auto jstr = reinterpret_cast<jstring>(env->GetObjectArrayElement(string_array, i));
        const char* raw_str = env->GetStringUTFChars(jstr, JNI_FALSE);
        result.emplace_back(raw_str);
        env->ReleaseStringUTFChars(jstr, raw_str);
    }
    return result;
}

static string jniStringToString(JNIEnv* env, jstring jstr)
{
    const char* raw_str = env->GetStringUTFChars(jstr, JNI_FALSE);
    string result(raw_str);
    env->ReleaseStringUTFChars(jstr, raw_str);
    return result;
}

// T O   J A V A

static
jobject
toJavaSentence(
    JNIEnv* env,
    const sentence_t& parsed_sentence,
    int sentenceIndex,
    jclass sentence_class,
    jmethodID sentence_ctor,
    jclass token_class,
    jmethodID token_ctor)
{
    int nTokens = static_cast<int>(parsed_sentence.size());

    // Token[] to return back to Java
    jobjectArray jtoken_array = CheckNotNull(env, env->NewObjectArray(nTokens - 1, token_class, nullptr));
    if (env->ExceptionCheck())
    {
        return nullptr;
    }

    for (int j = 1; j < nTokens; j++)
    {
        const token_t& token = parsed_sentence[j];

        const string& word = token.at("word");

        auto it = token.find("category");
        const string& category = it != token.end() ? it->second : "";

        string tag;
        it = token.find("upostag");
        if (const string& upostag = it != token.end() ? it->second : ""; !upostag.empty())
        {
            tag += "name: 'upostag' value: '";
            tag += upostag;
            tag += '\'';
        }
        it = token.find("xpostag");
        if (const string& xpostag = it != token.end() ? it->second : ""; !xpostag.empty())
        {
            if (!tag.empty())
                tag += ' ';
            tag += "name: 'xpostag' value: '";
            tag += xpostag;
            tag += '\'';
        }
        it = token.find("lemma");
        if (const string& lemma = it != token.end() ? it->second : ""; !lemma.empty())
        {
            if (!tag.empty())
                tag += ' ';
            tag += "name: 'lemma' value: '";
            tag += lemma;
            tag += '\'';
        }
        it = token.find("feats");
        if (const string& feats = it != token.end() ? it->second : ""; !feats.empty())
        {
            if (!tag.empty())
                tag += ' ';
            //tag += "name: 'feats' value: '";
            //tag += feats;
            //tag += "'";
            vector<string> features;
            split(feats, '|', features);
            for (const auto& feature : features)
            {
                vector<string> name_value;
                split(feature, '=', name_value);
                if (name_value.size() == 2)
                {
                    string& name = name_value[0];
                    string& value = name_value[1];
                    name[0] = static_cast<char>(tolower(name[0]));
                    tag += "name: '";
                    tag += name;
                    tag += "' value: '";
                    tag += value;
                    tag += '\'';
                }
            }
        }

        it = token.find("head");
        const string& head = it != token.end() ? it->second : "-1";

        it = token.find("label");
        const string& label = it != token.end() ? it->second : "";

        it = token.find("start");
        const string& start = it != token.end() ? it->second : "-1";

        it = token.find("end");
        const string& end = it != token.end() ? it->second : "-1";

        it = token.find("breaklevel");
        const string& breaklevel = it != token.end() ? it->second : "-1";

        LOGD("Token #%d '%s' l=%s t=%s h=%s\n", j, word.c_str(), label.c_str(), tag.c_str(), head.c_str());

        jstring jword = CheckNotNull(env, env->NewStringUTF(word.c_str()));
        int istart = static_cast<int>(strtol(start.c_str(), nullptr, 10));
        int iend = static_cast<int>(strtol(end.c_str(), nullptr, 10));
        jstring jcategory = CheckNotNull(env, env->NewStringUTF(category.c_str()));
        jstring jtag = CheckNotNull(env, env->NewStringUTF(tag.c_str()));
        jstring jlabel = CheckNotNull(env, env->NewStringUTF(label.c_str()));
        int ihead = static_cast<int>(strtol(head.c_str(), nullptr, 10));
        if (ihead > 0) // O-based
            ihead--;

        int ibreaklevel = static_cast<int>(strtol(breaklevel.c_str(), nullptr, 10));

        jobject jtoken = CheckNotNull(env, env->NewObject(token_class, token_ctor, sentenceIndex, j - 1, jword, istart, iend, jcategory, jtag, ihead, jlabel,
                                                          ibreaklevel));
        if (env->ExceptionCheck())
        {
            return nullptr;
        }
        env->SetObjectArrayElement(jtoken_array, j - 1, jtoken);
    }

    // Sentence as token0 (text as token[0]["text"], docid as token[0]["docid"]
    const token_t& token0 = parsed_sentence[0];

    const string& text = token0.at("text");

    auto it0 = token0.find("docid");
    const string& docid = it0 != token0.end() ? it0->second : "";

    it0 = token0.find("start");
    const string& start = it0 != token0.end() ? it0->second : "-1";
    int istart = static_cast<int>(strtol(start.c_str(), nullptr, 10));

    it0 = token0.find("end");
    const string& end = it0 != token0.end() ? it0->second : "-1";
    int iend = static_cast<int>(strtol(end.c_str(), nullptr, 10));

    jstring jtext = CheckNotNull(env, env->NewStringUTF(text.c_str()));
    jstring jdocid = CheckNotNull(env, env->NewStringUTF(docid.c_str()));
    jobject jsentence = env->NewObject(sentence_class, sentence_ctor, jtext, istart, iend, jtoken_array, jdocid);
    return jsentence;
}

static
jobjectArray
toJavaSentences(
    JNIEnv* env,
    const vector<sentence_t>& parsed_sentences)
{
    // check
    int i = 0;
    for (const auto& parsed_sentence : parsed_sentences)
    {
        LOGD("Sentence #%d: %zu tokens\n", i++, parsed_sentence.size());
        if (parsed_sentence.empty())
        {
            env->ThrowNew(env->FindClass(kIllegalStateException), "No token in sentence");
            return nullptr;
        }
    }

    // classes and constructors
    jclass sentence_class = CheckNotNull(env, env->FindClass(sentenceClass));
    if (env->ExceptionCheck())
    {
        return nullptr;
    }
    jmethodID sentence_ctor = CheckNotNull(env, env->GetMethodID(sentence_class, "<init>", sentenceCtor));
    if (env->ExceptionCheck())
    {
        return nullptr;
    }
    jclass token_class = CheckNotNull(env, env->FindClass(tokenClass));
    if (env->ExceptionCheck())
    {
        return nullptr;
    }
    jmethodID token_ctor = CheckNotNull(env, env->GetMethodID(token_class, "<init>", tokenCtor));
    if (env->ExceptionCheck())
    {
        return nullptr;
    }

    // Sentence[] to return back to Java
    const int n = static_cast<int>(parsed_sentences.size());
    jobjectArray sentence_array = CheckNotNull(env, env->NewObjectArray(n, sentence_class, nullptr));
    if (env->ExceptionCheck())
    {
        return nullptr;
    }

    i = 0;
    for (const auto& parsed_sentence : parsed_sentences)
    {
        jobject jsentence = toJavaSentence(env, parsed_sentence, i, sentence_class, sentence_ctor, token_class, token_ctor);
        env->SetObjectArrayElement(sentence_array, i, jsentence);
        i++;
    }
    return sentence_array;
}

// I N T E R F A C E

static string model_path;

extern "C" JNIEXPORT
jint
JNICALL Java_org_linpipe_JNI_version(
    [[maybe_unused]] JNIEnv* unused,
    [[maybe_unused]] jclass type)
{
    const int version = linpipe_version();
    return version;
}

extern "C" JNIEXPORT
jstring
JNICALL Java_org_linpipe_JNI_modelPath(
    JNIEnv* env,
    [[maybe_unused]] jobject /* thiz */)
{
    const string& s = model_path;
    return env->NewStringUTF(s.c_str());
}

// L O A D / U N L O A D

extern "C" JNIEXPORT
jlong
JNICALL Java_org_linpipe_JNI_load(
    JNIEnv* env,
    [[maybe_unused]] jclass type,
    jstring j_model_path)
{
    model_path = jniStringToString(env, j_model_path);

    const long handle = linpipe_load_h(model_path.c_str());
    return handle;
}

extern "C" JNIEXPORT
void
JNICALL Java_org_linpipe_JNI_unload(
    JNIEnv* env,
    [[maybe_unused]] jclass type,
    const jlong handle)
{
    if (handle == 0)
    {
        env->ThrowNew(env->FindClass(kIllegalStateException), "Cannot free null handle");
        return;
    }
    linpipe_unload_h(handle);
}

// P R E D I C T

extern "C" JNIEXPORT
jobjectArray
JNICALL Java_org_linpipe_JNI_parse(
    JNIEnv* env,
    [[maybe_unused]] jclass type,
    const jlong handle,
    jobjectArray input_texts)
{
    if (handle == 0)
    {
        env->ThrowNew(env->FindClass(kIllegalStateException), "Cannot parse with null handle");
        return nullptr;
    }

    // input
    const vector<string> texts = jniStringArrayToVector(env, input_texts);

    // parse
    vector<sentence_t> parsed_sentences;
    linpipe_parse_h(handle, texts, parsed_sentences);
    LOGD("Parsed %zu sentences\n", parsed_sentences.size());

    // interpret
    jobjectArray sentence_array = toJavaSentences(env, parsed_sentences);

    LOGD("Parsing done\n");
    return sentence_array;
}

extern "C" JNIEXPORT
jint JNICALL JNI_OnLoad(JavaVM* vm, void* reserved) {
    // the minimum JNI version your library requires
    // On Android: JNI_VERSION_1_6 remains the standard baseline in NDK guides and examples
    return JNI_VERSION_1_6;
}

extern "C" JNIEXPORT
void JNICALL JNI_OnUnload(JavaVM* vm, void* reserved) {
}